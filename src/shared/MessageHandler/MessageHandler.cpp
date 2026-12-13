#include "MessageHandler.h"
#include "../Settings.h"

// peripheralShake = false;
unsigned long peripheralShakenTimeStamp = 0;
bool peripheralShaken = false;

void onReceive(const uint8_t* data, int length) {
    MessageType type = (MessageType)data[0];

    switch(type){
        case MessageType::SHAKE:
            Serial.println("Received: Peripheral Shook!");
            peripheralShaken = true;
            peripheralShakenTimeStamp = millis();

            break;
        case MessageType::ANSWER_SUBMIT: {
            if(length < 2) return;
            uint8_t answer = data[1];
            Serial.println("Received: Peripheral's answer to question");
            Serial.println(answer);
            break;
        }
        default:
            Serial.println("Unknown message type!");
            break;
    }

    // for (int i = 0; i < length; i++) {
    //     Serial.print((char)data[i]);
    // }

    Serial.println();
}

