#include "LocalState.h"
#include <string.h>

DeviceState localState;

// void DeviceState::recordAnswer(const char *answer){
//   if(answerSubmitted) return;

//   answerSubmitted = true;
//   strncpy(currentAnswer, answer, sizeof(currentAnswer)-1);
//   currentAnswer[sizeof(currentAnswer) - 1] = '\0';
// }

void DeviceState::setShake(bool isShaken, unsigned long timestamp){
  shakeDetected = isShaken;
  if(shakeDetected){
    lastShakeTime = timestamp;
  }
}

// void DeviceState::startNewRound(int newRoundId){
//   roundId = newRoundId;
//   shakeDetected = false;
//   answerSubmitted = false;
//   currentAnswer[0] = '\0';
// }