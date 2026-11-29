#include "Button.h"

Buttons optionBtns;

void Buttons::initializeButtons(){
    for(int pin = 0; pin < COUNT; pin++){
        pinMode(BUTTON_PINS[pin], INPUT_PULLUP);
        states[pin].currentState = false;
        states[pin].lastReading = false;
        states[pin].previousState = false;
        states[pin].lastChangeTime = millis();
    };
}

void Buttons::update() {
    for (int i = 0; i < COUNT; i++) {
        bool reading = digitalRead(BUTTON_PINS[i]) == LOW;

        if (reading != states[i].lastReading) {
            states[i].lastChangeTime = millis();
            states[i].lastReading = reading;
        }

        states[i].previousState = states[i].currentState; // previousState doesn't follow the volatile lastReading, but determines the established last stable state.

        if (millis() - states[i].lastChangeTime >= DEBOUNCE_DELAY) {
            states[i].currentState = reading;
        }

    }
}

bool Buttons::isPressed(int btn){
    return states[btn].currentState && !states[btn].previousState;
}