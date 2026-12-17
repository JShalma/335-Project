#ifndef BUZZER_H
#define BUZZER_H

#include <Arduino.h>
#include "../Settings.h"

enum class BuzzerMusic : uint8_t
{
    NONE = 0,
    STARTUP = 1,
    SHAKE = 2,
    CORRECT_ANSWER = 3,
    INCORRECT_ANSWER = 4,
    WIN = 5,
    LOSE = 6
};

void onBuzzer(int frequency, unsigned long duration = 0);
void offBuzzer();

void playMusic(BuzzerMusic music);
void updateBuzzer();
bool isMusicPlaying();

#endif
