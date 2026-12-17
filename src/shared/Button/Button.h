#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>
#include "../Settings.h"

#define COUNT 2
#define DEBOUNCE_DELAY 50

struct ButtonState
{
    bool currentState;
    bool lastReading;
    bool previousState;
    bool pressed;
    unsigned long lastChangeTime;
};

class Buttons
{
private:
    ButtonState states[COUNT];
    void updateSelection(int btn);
    int selection = 0;

public:
    void initializeButtons();
    void update();
    bool isPressed(int btn);
    int getSelection(int maxSelection);
    void resetSelection();
};

extern Buttons optionBtns;

#endif