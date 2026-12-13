#include "CentralFunctions.h"
#include "./Game.h"
#include "../shared/State/LocalState.h"
#include "../shared/Settings.h"


void debugShakeSync(){
  static unsigned long lastDebug = 0;
  if (millis() - lastDebug >= 500) {
      lastDebug = millis();

      Serial.print("Central shake: ");
      Serial.print(localState.isShakeDetected());

      Serial.print(" | Peripheral shake: ");
      Serial.print(bleObj.peripheralShaken);

      Serial.print(" | Central timestamp: ");
      Serial.print(localState.getLastShakeTime());

      Serial.print(" | Peripheral timestamp: ");
      Serial.println(bleObj.peripheralShakenTimeStamp);
  }
}

bool validateShakeSync(){
  const unsigned long SYNC_WINDOW = 1000;
  if(localState.isShakeDetected() && bleObj.peripheralShaken){
    unsigned long centralTime = localState.getLastShakeTime();
    Serial.println("Well the shakes were detected even if the timing wasn't enough.");
    unsigned long diff = (centralTime > bleObj.peripheralShakenTimeStamp) ? centralTime - bleObj.peripheralShakenTimeStamp : bleObj.peripheralShakenTimeStamp - centralTime;

    if(diff <= SYNC_WINDOW){
      return true;
    }
    else if (diff > SYNC_WINDOW) {
      Serial.println("Shakes were not synchronized");
      localState.setShake(false, millis());
      bleObj.peripheralShaken = false;
      return false;
    }
  }
   return false;
}

bool validateRound(){
  if(GameState.numberQuestionsAsked < QUESTIONS_PER_ROUND){
    return true;
  }
  else if(GameState.numberQuestionsAsked >= QUESTIONS_PER_ROUND){
    localState.roundComplete = true;
    Serial.println("The round is over");
    localState.setShake(false, millis());
    bleObj.peripheralShaken = false;
    return false;
  }
  return false;
}