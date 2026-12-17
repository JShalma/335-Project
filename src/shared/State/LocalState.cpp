#include "LocalState.h"
#include <string.h>

DeviceState localState;

void DeviceState::recordAnswer(int answer){
  currentAnswer = answer;
}

void DeviceState::recordOtherAnswer(int answer){
  otherAnswer = answer;
}

void DeviceState::recordGuess(int guess){
  currentGuess = guess;
}

void DeviceState::recordOtherGuess(int guess){
  otherGuess = guess;
}

void DeviceState::resetAnswers(){
  currentAnswer = -1;
  otherAnswer = -1;
  currentGuess = -1;
  otherGuess = -1;
}

void DeviceState::updateStats(){
  if(isGuessCorrect()) myStats.correctGuesses++;
  else myStats.incorrectGuesses++;

  if(otherGuess == currentAnswer) otherStats.correctGuesses++;
  else otherStats.incorrectGuesses++;
}

void DeviceState::resetGame(){
  resetAnswers();
  myStats = {0, 0};
  otherStats = {0, 0};
  roundComplete = false;
  shakeDetected = false;
}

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