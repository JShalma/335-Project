#ifndef LOCALSTATE_H
#define LOCALSTATE_H

#include <stdint.h>
#include "../Settings.h"
#include "GameTypes.h"

class DeviceState {
public:
  uint8_t playerId = 0;
  bool displayReady = false;
  bool imuReady = false;
  bool bleConnected = false;
  
  bool roundComplete = false;
  Question currentQuestion;
  PlayerStatistics myStats = {0, 0};
  PlayerStatistics otherStats = {0, 0};
  
  void setShake(bool isShaken, unsigned long timestamp);
  bool isShakeDetected() const { return shakeDetected; }
  unsigned long getLastShakeTime() const { return lastShakeTime; }

  void recordAnswer(int answer);
  void recordOtherAnswer(int answer);
  void recordGuess(int guess);
  void recordOtherGuess(int guess);
  void resetAnswers();
  int getCurrentAnswer() const { return currentAnswer; }
  int getOtherAnswer() const { return otherAnswer; }
  int getCurrentGuess() const { return currentGuess; }
  int getOtherGuess() const { return otherGuess; }
  bool otherPlayerDone() const { return otherAnswer != -1 && otherGuess != -1; }
  bool isGuessCorrect() const { return currentGuess == otherAnswer; }
  void updateStats();
  void resetGame();
  // void startNewRound(int newRoundId);
  // int getRoundId() const { return roundId; }

private:
  bool shakeDetected = false;
  unsigned long lastShakeTime = 0;

  int currentAnswer = -1; // -1 = not answered yet
  int otherAnswer = -1;
  int currentGuess = -1;
  int otherGuess = -1;
  // int roundId = 0;
};

extern DeviceState localState;

#endif