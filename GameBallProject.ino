#include "src/shared/IMU/Accelerometer.h"
#include "src/shared/Display/Display.h"
#include "src/shared/State/LocalState.h"
#include "src/shared/MessageHandler/MessageHandler.h"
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
  CentralBLE bleObj;

#endif

// const char* array[] = {"Question 1", "Question 2", "Question 3"};
void setup() {
  Serial.begin(115200);
  localState.playerId = 1;
  localState.imuReady = beginIMU();
  localState.displayReady = beginDisplay();
  pinMode(LED_BUILTIN, OUTPUT);
  // optionBtns.initializeButtons();
  // Serial.println(localState.playerId);
  bleObj.bleSetup();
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

void loop() {
   bleObj.bleUpdate();

  // #if IS_CENTRAL
  //   static bool sent = false;

  //   if (bleObj.bleConnected() && !sent) {
  //     uint8_t packet[] = {
  //       (uint8_t)MessageType::REVEAL_ANSWER,
  //       (uint8_t)1
  //     };

  //     if (bleObj.bleWriteChunk(packet, sizeof(packet))) {
  //         Serial.println("Central message sent!");
  //         sent = true;
  //     }
  //   }
  // #endif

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
    unsigned long diff = (localState.getLastShakeTime() > peripheralShakenTimeStamp) ? (localState.getLastShakeTime() - peripheralShakenTimeStamp) : (peripheralShakenTimeStamp - localState.getLastShakeTime());
    if(diff < 1000){
      Serial.println("The peripheral was shaken 2.0 so I'm going to send the question to it: ");
      Question q = getQuestionFromJSON(questionId);

      if (bleObj.bleConnected()) {
        uint8_t packet[] = {
          (uint8_t)MessageType::NEXT_QUESTION,
          (uint8_t)questionId
        };

        if (bleObj.bleWriteChunk(packet, sizeof(packet))) {
            Serial.println("Central message sent!");
            displayQuestion(q.option_a, q.option_b);
            ++questionId;
            // peripheralShake = false;
        }
      }

    }
    #endif

  // #if IS_CENTRAL
  //   if(peripheralShake){

  //   }
  // #endif

  #if !IS_CENTRAL
    if(bleObj.questionReceived != 0){
      Question q = getQuestionFromJSON(bleObj.questionReceived);
      displayQuestion(q.option_a, q.option_b);
      bleObj.questionReceived = 0;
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

  
  // /* Code for display Test */
  // displayQuestion(array[count%3]);
  // delay(1000);


  // /* Code for Buttons Test */
  // optionBtns.update();
  // for(int i = 0; i < 3; i++){
  //   if(optionBtns.isPressed(i)){
  //     Serial.print("BUTTON ");
  //     Serial.print(BUTTON_PINS[i]);
  //     Serial.println(" is Pressed!!");
  //   };
  // }

  // /* Code for Buzzer Test */
  // onBuzzer(256);
  // delay(2000);
  // offBuzzer();
}
