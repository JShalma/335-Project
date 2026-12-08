#include "MessageHandler.h"
#include "../Settings.h"

void onReceive(const uint8_t* data, int length) {
    Serial.print("Received: ");

    for (int i = 0; i < length; i++) {
        Serial.print((char)data[i]);
    }

    Serial.println();
}

// bool bleSend(const uint8_t* d, size_t n, ) {
//  if (!bleConnected()) return false;
//  for (size_t i = 0; i < n; i += CHUNK) {
//    size_t c = (n - i < CHUNK) ? n - i : CHUNK;
//    if (!writeChunk(d + i, c)) return false;
//  }
//  return true;
// }

// bool bleSend(const char* s) { 
//     return bleSend((const uint8_t*)s, strlen(s)); 
// }

// bool bleSend(const String& s) { 
//     return bleSend((const uint8_t*)s.c_str(), s.length()); 
// }
