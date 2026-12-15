#include "src/shared/IMU/Accelerometer.h"
#include "src/shared/Display/Display.h"
#include "src/shared/State/LocalState.h"
// #include "src/shared/MessageHandler/MessageHandler.h"
#include "src/shared/Button/Button.h"
#include "src/shared/Buzzer/Buzzer.h"
#include "src/shared/Question/Question.h"
#include "src/shared/Settings.h"

#define SHAKE_G 3.0     // accel magnitude (g) that counts as a shake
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



void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("Starting setup...");
  localState.playerId = 1;
    Serial.println("Player ID initialized");

  localState.imuReady = beginIMU();
    Serial.println("IMU initialized");

  localState.displayReady = beginDisplay();
    Serial.println("Display initialized");

  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  digitalWrite(9, LOW);
  digitalWrite(10, LOW);
  optionBtns.initializeButtons();
  // Serial.println(localState.playerId);
    Serial.println("Starting BLE...");

  bleObj.bleSetup();
  Serial.println("BLE setup finished!");

  Serial.println("Setup complete!");
  // localState.bleConnected = bleObj.bleConnected();
  // displayQuestion(array[0]);

}

bool bleSend(const uint8_t* d, size_t n) {
 if (!(bleObj.bleConnected())) return false;
 for (size_t i = 0; i < n; i += CHUNK) {
   size_t c = (n - i < CHUNK) ? n - i : CHUNK;
   if (!(bleObj.bleWriteChunk(d + i, c))) return false;
 }
 return true;
}

bool bleSend(const char* s) { 
    return bleSend((const uint8_t*)s, strlen(s)); 
}

bool bleSend(const String& s) { 
    return bleSend((const uint8_t*)s.c_str(), s.length()); 
}

static unsigned long timeLapse = 0;
int questionId = 1;

// template <typename Func>

void loop() {
  bleObj.bleUpdate();

  static unsigned long lastShakeSent = 0;
  bool shake = isShakeDetected(IMU_MS, SHAKE_G);

  if (shake && millis() - lastShakeSent >= 750) {
    lastShakeSent = millis();
    localState.setShake(shake, lastShakeSent);

    Serial.println("SHAKE DETECTED!");

    #if !IS_CENTRAL
      uint8_t packet[] = {
        (uint8_t)MessageType::SHAKE
      };

      if (bleSend(packet, sizeof(packet))) {
        Serial.println("Shake message sent!");
      } else {
        Serial.println("Could not send shake message!");
      }
      
    #endif

  }
  #if IS_CENTRAL

    debugShakeSync();
    // bool validShakeSync = validateShakeSync();
    if(validateShakeSync()){
      if(validateRound()){
        // if(GameState.numberQuestionsAsked < QUESTIONS_PER_ROUND){
        // Question q = getQuestionFromJSON(questionId);
        localState.currentQuestion = getQuestionFromJSON(questionId);
        bool sent = sendPacket({
          static_cast<std::uint8_t>(MessageType::NEXT_QUESTION),
          static_cast<std::uint8_t>(questionId)
        },
        []() {
          Serial.println("Central message sent!");
          GameState.numberQuestionsAsked += 1;
          localState.setShake(false, millis());
          bleObj.peripheralShaken = false;
        }
        );
        if(sent){
          displayQuestion(localState.currentQuestion.options, 0);
          ++questionId;
        }
        // }
      }
      else{
        bool sent = sendPacket({
          (uint8_t)MessageType::REVEAL_ROUND_RESULT
        },
        []() {
          Serial.println("Central message sent!");
        }
        );
        if(sent){
          displayMessage("The Round is Over");
        }
      }
    }
    // if(localState.isShakeDetected() && bleObj.peripheralShaken){
    //   unsigned long centralTime = localState.getLastShakeTime();
    //   Serial.println("Well the shakes were detected even if the timing wasn't enough.");
    //   unsigned long diff = (centralTime > bleObj.peripheralShakenTimeStamp) ? centralTime - bleObj.peripheralShakenTimeStamp : bleObj.peripheralShakenTimeStamp - centralTime;

    //   if(diff <= SYNC_WINDOW){
    //     Serial.print("Synchronized shake! Difference: ");
    //     Serial.println(diff);
    //     if(GameState.numberQuestionsAsked < QUESTIONS_PER_ROUND){
    //       Question q = getQuestionFromJSON(questionId);

    //       if (bleObj.bleConnected()) {
    //         uint8_t packet[] = {
    //           (uint8_t)MessageType::NEXT_QUESTION,
    //           (uint8_t)questionId
    //         };

    //         if (bleObj.bleWriteChunk(packet, sizeof(packet))) {
    //             Serial.println("Central message sent!");
    //             displayQuestion(q.option_a, q.option_b);
    //             ++questionId;
    //             GameState.numberQuestionsAsked += 1;
    //             localState.setShake(false, millis());
    //             bleObj.peripheralShaken = false;
    //         }
    //       }
    //     }
    //     else if(GameState.numberQuestionsAsked >= QUESTIONS_PER_ROUND){
    //       localState.roundComplete = true;
    //       Serial.println("The round is over");
    //       if (bleObj.bleConnected()) {
    //         uint8_t packet[] = {
    //           (uint8_t)MessageType::REVEAL_ROUND_RESULT
    //         };

    //         if (bleObj.bleWriteChunk(packet, sizeof(packet))) {
    //             Serial.println("Central message sent!");
    //             displayMessage("The Round is Over");
    //         }
    //       }
    //       localState.setShake(false, millis());
    //       bleObj.peripheralShaken = false;
    //     }
    //   }
    //   else if (diff > SYNC_WINDOW) {
    //     Serial.println("Shakes were not synchronized");
    //     localState.setShake(false, millis());
    //     bleObj.peripheralShaken = false;
    //   }
    // }
  #endif

  #if !IS_CENTRAL
    if(bleObj.questionReceived != 0){
      localState.currentQuestion = getQuestionFromJSON(bleObj.questionReceived);
      // let options
      
      displayQuestion(localState.currentQuestion.options, 0);
      // displayQuestion(q.options[0], q.option_b);
      bleObj.questionReceived = 0;
    }
    else if(localState.roundComplete){
      displayMessage("The Round is Over");
    }
  #endif

    // if (millis() - timeLapse >= 60000) {
    // timeLapse = millis();
    // uint8_t packet[] = {
    //   (uint8_t)MessageType::ANSWER_SUBMIT,
    //   (uint8_t)0
    // };
    // if (bleSend(packet, sizeof(packet))) {
    //   Serial.println("Answer Submitted!");
    // } else {
    //   Serial.println("Could not send answer!");
    // }
    // }

  /* Code for LocalState round update test */
  // localState.startNewRound(localState.getRoundId() + 1);
  // int count = localState.getRoundId();


  /* Code for Buttons Test */
  optionBtns.update();
  for(int i = 0; i < 2; i++){
    if(optionBtns.isPressed(i)){
      int selection = optionBtns.getSelection();
      Serial.print("Selection:");
      Serial.println(selection);
      displayQuestion(localState.currentQuestion.options, selection);
      Serial.print("BUTTON ");
      Serial.print(BUTTON_PINS[i]);
      Serial.println(" is Pressed!!");
    };
  }  

  // /* Code for Buzzer Test */

  // int buzzerValues[] = {256, 512, 1024, 2048, 3072, 4096};
  // for (int i = 0; i < 7; i++) {
  //   if (i == 6) {
  //     offBuzzer(); 
  //   }
  //   else {
  //     onBuzzer(buzzerValues[i]);
  //   }
  //   Serial.print("Setting buzzer to sound");
  //   Serial.println(i);
  //   delay(600);
  // }
    
  // delay(2000);
}
