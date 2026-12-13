#ifndef MESSAGE_HANDLER_H
#define MESSAGE_HANDLER_H

#include <stdint.h>
#include <arduino.h>

enum class MessageType : uint8_t{
    SHAKE = 1,
    ANSWER_SUBMIT = 2,
    REVEAL_ANSWER = 3,
    REVEAL_ROUND_RESULT = 4,
    NEXT_ROUND = 5,
    NEXT_QUESTION = 6
};

extern unsigned long peripheralShakenTimeStamp;
extern bool peripheralShaken;

void onReceive(const uint8_t* data, int length);

#endif