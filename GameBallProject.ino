#include "src/shared/IMU/Accelerometer.h"
#include "src/shared/Display/Display.h"
#include "src/shared/State/LocalState.h"
// #include "src/shared/MessageHandler/MessageHandler.h"
#include "src/shared/Button/Button.h"
#include "src/shared/Buzzer/Buzzer.h"
#include "src/shared/Question/Question.h"
#include "src/shared/Settings.h"
#include "src/shared/State/GameTypes.h"

#define SHAKE_G 3.0 // accel magnitude (g) that counts as a shake
#define IMU_MS 50

#if !IS_CENTRAL // peripheral
#include "./src/peripheral/BLEPeripheral.h"
PeripheralBLE bleObj;

#elif IS_CENTRAL // central
#include "./src/central/CentralBLE.h"
#include "./src/central/Game.h"
#include "./src/central/CentralFunctions.h"
CentralBLE bleObj;
Game GameState;

#endif

void setup()
{
  Serial.begin(115200);
  delay(2000);

  Serial.println("Starting setup...");
  localState.playerId = 1;
  Serial.println("Player ID initialized");

  localState.imuReady = beginIMU();
  Serial.println("IMU initialized");

  localState.displayReady = beginDisplay();
  Serial.println("Display initialized");
  // displayMessage("Welcome! Shake to begin a game of 'Would You Rather?'");

  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  digitalWrite(9, LOW);
  digitalWrite(10, LOW);
  optionBtns.initializeButtons();
  // Serial.println(localState.playerId);
  Serial.println("Starting BLE...");

  displayMessage("Trying to establish connection to other Torb(TM)...");
  bleObj.bleSetup();
  Serial.println("BLE setup finished!");

  Serial.println("Setup complete!");
  // localState.bleConnected = bleObj.bleConnected();
  // displayQuestion(array[0]);
}

bool bleSend(const uint8_t *d, size_t n)
{
  if (!(bleObj.bleConnected()))
    return false;
  for (size_t i = 0; i < n; i += CHUNK)
  {
    size_t c = (n - i < CHUNK) ? n - i : CHUNK;
    if (!(bleObj.bleWriteChunk(d + i, c)))
      return false;
  }
  return true;
}

bool bleSend(const char *s)
{
  return bleSend((const uint8_t *)s, strlen(s));
}

bool bleSend(const String &s)
{
  return bleSend((const uint8_t *)s.c_str(), s.length());
}

static unsigned long timeLapse = 0;
int questionId = 0;

static GamePhase PHASE = LOBBY;
static unsigned long phaseStart = 0;
static bool wasConnected = false;

void resetToLobby()
{
  localState.resetGame();
  optionBtns.resetSelection();
#if IS_CENTRAL
  GameState.numberQuestionsAsked = 0;
  bleObj.peripheralShaken = false;
#endif
  wasConnected = false; // makes the lobby draw the welcome message again
  PHASE = LOBBY;
  phaseStart = millis();
}

void startQuestion(int id)
{
  questionId = id;
  localState.currentQuestion = getQuestionFromJSON(id);
  localState.resetAnswers();
  optionBtns.resetSelection();
  displayQuestion(localState.currentQuestion.options, 0);
  PHASE = ANSWER_OWN;
  phaseStart = millis();
}

void showGameOver()
{
  int myScore = localState.myStats.correctGuesses;
  int otherScore = localState.otherStats.correctGuesses;

  displayGameOver(myScore, otherScore);
  playMusic(myScore >= otherScore ? BuzzerMusic::WIN : BuzzerMusic::LOSE); // a tie plays WIN on both
  PHASE = GAME_OVER;
  phaseStart = millis();
}

#if IS_CENTRAL
void sendNextQuestion()
{
  if (GameState.numberQuestionsAsked == 0)
    GameState.shuffleQuestions();

  int nextId = GameState.nextQuestionId();
  bool sent = sendPacket({static_cast<std::uint8_t>(MessageType::NEXT_QUESTION),
                          static_cast<std::uint8_t>(nextId)},
                         []()
                         {
                           GameState.numberQuestionsAsked++;
                           localState.setShake(false, millis());
                           bleObj.peripheralShaken = false;
                         });
  if (sent)
  {
    startQuestion(nextId);
  }
}
#endif

void loop()
{
  bleObj.bleUpdate();
  optionBtns.update();
  updateBuzzer();

  static unsigned long lastShakeTime = 0;
  bool shook = isShakeDetected(IMU_MS, SHAKE_G) && millis() - lastShakeTime >= 750;
  if (shook)
  {
    lastShakeTime = millis();
    Serial.println("Shake detected!");
    localState.setShake(true, lastShakeTime);
    if (!isMusicPlaying() && millis() - phaseStart >= 1500)
      playMusic(BuzzerMusic::SHAKE);
  }

  switch (PHASE)
  {
  case LOBBY:
  {
    bool connected = bleObj.bleConnected();

    if (connected && !wasConnected)
    {
      displayMessage("Welcome! Shake to begin a game of 'Would You Rather?'");
      playMusic(BuzzerMusic::STARTUP);
    }
    if (!connected && wasConnected)
      displayMessage("Trying to establish connection to other Torb(TM)...");

    wasConnected = connected;

    if (!connected)
      break;

#if IS_CENTRAL
    if (millis() - phaseStart >= 1500 && validateShakeSync())
    {
      sendNextQuestion();
    }
#else
    if (shook && millis() - phaseStart >= 1500)
    {
      uint8_t packet[] = {(uint8_t)MessageType::SHAKE};
      if (!bleSend(packet, sizeof(packet)))
        Serial.println("Could not send shake message!");
    }

    if (bleObj.questionReceived != 0)
    {
      int id = bleObj.questionReceived;
      bleObj.questionReceived = 0;
      startQuestion(id);
    }
#endif
    break;
  }
  case ANSWER_OWN:
    for (int i = 0; i < 2; i++)
    {
      if (optionBtns.isPressed(i))
      {
        int selection = optionBtns.getSelection(2); // 2 is the number of options
        displayQuestion(localState.currentQuestion.options, selection);
      };
    }
    if (shook && millis() - phaseStart >= 1500)
    {
      int selection = optionBtns.getSelection(2);
      uint8_t packet[] = {(uint8_t)MessageType::ANSWER_SUBMIT,
                          (uint8_t)selection};
      if (bleSend(packet, sizeof(packet)))
      {
        localState.recordAnswer(selection);
        optionBtns.resetSelection();
        PHASE = GUESS_OTHER;
        displayMessage("Now guess what the other player answered! Press any button to continue.");
        phaseStart = millis();
      }
      else
      {
        Serial.println("Could not send answer message!");
      }
    }
    break;
  case GUESS_OTHER:
  {
    static bool optionsShown = false;
    for (int i = 0; i < 2; i++)
    {
      if (optionBtns.isPressed(i))
      {
        if (!optionsShown)
        {
          optionsShown = true;
          optionBtns.resetSelection(); // first press only opens the options
        }
        int selection = optionBtns.getSelection(2);
        displayQuestion(localState.currentQuestion.options, selection, "What did they pick?");
      }
    }
    if (optionsShown && shook && millis() - phaseStart >= 1500)
    {
      int selection = optionBtns.getSelection(2);
      uint8_t packet[] = {(uint8_t)MessageType::GUESS_SUBMIT,
                          (uint8_t)selection};
      if (bleSend(packet, sizeof(packet)))
      {
        localState.recordGuess(selection);
        optionBtns.resetSelection();
        optionsShown = false;
        PHASE = WAIT_PEER;
        displayMessage("Waiting for the other player...");
        phaseStart = millis();
      }
      else
      {
        Serial.println("Could not send guess message!");
      }
    }
    break;
  }
  case WAIT_PEER:
    if (localState.otherPlayerDone())
    {
      localState.updateStats();
      displayMessage(localState.isGuessCorrect() ? "Your guess was correct!"
                                                 : "Your guess was incorrect!");
      playMusic(localState.isGuessCorrect() ? BuzzerMusic::CORRECT_ANSWER
                                            : BuzzerMusic::INCORRECT_ANSWER);
      PHASE = SHOW_RESULT;
      phaseStart = millis();
    }
    break;
  case SHOW_RESULT:
    if (millis() - phaseStart < 2000)
      break;

#if IS_CENTRAL
    if (validateRound())
    {
      sendNextQuestion();
    }
    else
    {
      uint8_t packet[] = {(uint8_t)MessageType::REVEAL_ROUND_RESULT};
      if (bleSend(packet, sizeof(packet)))
        showGameOver();
    }
#else
    if (bleObj.questionReceived != 0)
    {
      int id = bleObj.questionReceived;
      bleObj.questionReceived = 0;
      startQuestion(id);
    }
    else if (localState.roundComplete)
    {
      showGameOver();
    }
#endif
    break;
  case GAME_OVER:
  {
#if IS_CENTRAL
    if (validateShakeSync())
    {
      uint8_t packet[] = {(uint8_t)MessageType::NEXT_ROUND};
      if (bleSend(packet, sizeof(packet)))
        resetToLobby();
    }
#else
    if (shook)
    {
      uint8_t packet[] = {(uint8_t)MessageType::SHAKE};
      if (!bleSend(packet, sizeof(packet)))
        Serial.println("Could not send shake message!");
    }

    if (!localState.roundComplete)
      resetToLobby();
#endif
    break;
  }
  default:
    break;
  }
}
