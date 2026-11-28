#ifndef MESSAGE_HANDLER_H
#define MESSAGE_HANDLER_H

#include <stdint.h>
#include <arduino.h>

void onReceive(const uint8_t* data, int length);

#endif