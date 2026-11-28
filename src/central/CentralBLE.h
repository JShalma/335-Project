#ifndef CENTRAL_BLE_H
#define CENTRAL_BLE_H

#include <ArduinoBLE.h>
#include <stdint.h>

void centralBleSetup();
void centralBleUpdate();
bool centralBleConnected();

bool centralWriteChunk(const uint8_t* d, int n);
void onReceive(const uint8_t* d, int n);

#endif