#ifndef BUZZER_H
#define BUZZER_H

#include "../Settings.h"

void onBuzzer(int frequency) { tone(BUZZER_PIN, frequency); };
void offBuzzer() { noTone(BUZZER_PIN); };

#endif