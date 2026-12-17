#include "Button.h"

Buttons optionBtns;

void Buttons::initializeButtons()
{
    for (int pin = 0; pin < COUNT; pin++)
    {
        pinMode(BUTTON_PINS[pin], INPUT_PULLUP);
        states[pin].currentState = true;
        states[pin].lastReading = true;
        states[pin].previousState = true;
        states[pin].pressed = false;
        states[pin].lastChangeTime = millis();
    }
}

void Buttons::update()
{
    for (int i = 0; i < COUNT; i++)
    {

        bool reading = digitalRead(BUTTON_PINS[i]);
        states[i].pressed = false;

        if (reading != states[i].lastReading)
        {
            states[i].lastChangeTime = millis();
            states[i].lastReading = reading;
        }

        if (millis() - states[i].lastChangeTime >= DEBOUNCE_DELAY)
        {
            if (reading != states[i].currentState)
            {
                states[i].previousState = states[i].currentState;
                states[i].currentState = reading;

                if (!states[i].currentState)
                {
                    states[i].pressed = true;
                }
            }
        }
    }
}

void Buttons::updateSelection(int btn)
{
    // btn = 0, 1
    Serial.print("This is btn:");
    Serial.println(btn);
    if (btn == BUTTON_UP)
    {
        selection -= 1;
        Serial.println("Moving up!");
    }
    else if (btn == BUTTON_DOWN)
    {
        selection += 1;
        Serial.println("Moving down!");
    }
}

int Buttons::getSelection(int maxSelection)
{
    if (selection >= maxSelection)
        selection = 0;
    if (selection < 0)
        selection = maxSelection - 1;
    return selection;
}

void Buttons::resetSelection()
{
    selection = 0;
}

bool Buttons::isPressed(int btn)
{
    if (btn < 0 || btn >= COUNT)
    {
        return false;
    }
    if (states[btn].pressed)
    {
        Serial.println("The button was pressed, so updateSelection should be called");
        updateSelection(btn);
    }
    return states[btn].pressed;
}