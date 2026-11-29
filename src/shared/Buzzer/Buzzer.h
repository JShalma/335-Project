#ifndef BUZZER_H
#define BUZZER_H

#include "../Settings.h"

void onBuzzer(int frequency) { tone(BUZZER_PIN, 1000); };
void offBuzzer() { noTone(BUZZER_PIN); };

#endif