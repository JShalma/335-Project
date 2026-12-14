#ifndef LOCALSTATE_H
#define LOCALSTATE_H

#include <stdint.h>
#include "../Settings.h"

class DeviceState {
public:
  uint8_t playerId = 0;
  bool displayReady = false;
  bool imuReady = false;
  bool bleConnected = false;
  
  bool roundComplete = false;
  Question currentQuestion;
  
  void setShake(bool isShaken, unsigned long timestamp);
  bool isShakeDetected() const { return shakeDetected; }
  unsigned long getLastShakeTime() const { return lastShakeTime; }

  // void recordAnswer(const char* answer);
  // void startNewRound(int newRoundId);
  // int getRoundId() const { return roundId; }
  // bool hasSubmittedAnswer() const { return answerSubmitted; }
  // const char* getCurrentAnswer() const { return currentAnswer; }

private:
  bool shakeDetected = false;
  unsigned long lastShakeTime = 0;

  // int roundId = 0;
  // bool answerSubmitted = false;
  // char currentAnswer[64] = "";
};

extern DeviceState localState;

#endif