#ifndef MESSAGE_HANDLER_H
#define MESSAGE_HANDLER_H

#include <stdint.h>
#include <arduino.h>

void onReceive(const uint8_t* data, int length);
// bool bleSend(const uint8_t* d, size_t n);
// bool bleSend(const char* s);
// bool bleSend(const String& s);

#endif