#ifndef GAME_H
#define GAME_H

#include "../shared/Settings.h"

class Game{
    public:
    int numberQuestionsAsked = 0;
    void shuffleQuestions();
    int nextQuestionId() const { return questionOrder[numberQuestionsAsked]; }

    private:
    int questionOrder[QUESTIONS_PER_ROUND] = {0};
}

extern GameState;

#endif