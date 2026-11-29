#ifndef BUTTON_H
#define BUTTON_H

#include "../Settings.h"
#include <Arduino.h>

const int COUNT = sizeof(BUTTON_PINS)/sizeof(BUTTON_PINS[0]);

class Buttons{
public:
  void initializeButtons();
  bool isPressed(int btn);
  void update();

private:
  // const int pins[COUNT] = BUTTON_PINS;
  const unsigned long DEBOUNCE_DELAY = 50;
  struct ButtonState {
    bool currentState = false;
    bool lastReading = false;
    bool previousState = false;
    unsigned long lastChangeTime = 0;
  };
  ButtonState states[COUNT];
};

extern Buttons optionBtns;

#endif