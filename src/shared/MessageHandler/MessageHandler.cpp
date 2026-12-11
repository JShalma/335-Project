#include "MessageHandler.h"
#include "../Settings.h"

void onReceive(const uint8_t* data, int length) {
    Serial.print("Received: ");

    for (int i = 0; i < length; i++) {
        Serial.print((char)data[i]);
    }

    Serial.println();
}
