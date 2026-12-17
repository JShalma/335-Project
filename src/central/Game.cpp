#include "Game.h"

#include "../shared/Settings.h"
#include <Arduino.h>

// Picks QUESTIONS_PER_ROUND different question ids in random order
void Game::shuffleQuestions(){
  randomSeed(micros()); // depends on when the players shook, so it differs each game

  int ids[TOTAL_QUESTIONS];
  for(int i = 0; i < TOTAL_QUESTIONS; i++) ids[i] = i + 1;

  for(int i = 0; i < QUESTIONS_PER_ROUND; i++){
    int j = random(i, TOTAL_QUESTIONS);
    int picked = ids[j];
    ids[j] = ids[i];
    ids[i] = picked;
    questionOrder[i] = picked;
  }
}
