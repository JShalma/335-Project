#ifndef GAMETYPES_H
#define GAMETYPES_H

#include <stdint.h>

enum GamePhase
{
  LOBBY,
  ANSWER_OWN,
  GUESS_OTHER,
  WAIT_PEER,
  SHOW_RESULT,
  GAME_OVER
};

struct PlayerStatistics
{
  int correctGuesses;
  int incorrectGuesses;
};

struct PlayerAnswer
{
  char player1Answer[32];
  char player2Answer[32];
};

struct GameState
{
  GamePhase phase;
  int roundId;
  char question[32];

  bool player1Shakes;
  bool player2Shakes;

  bool player1Answered;
  bool player2Answered;

  PlayerAnswer playersAnswers;
  PlayerAnswer playersGuesses;
};

#endif