#ifndef PERIPHERAL_BLE_H
#define PERIPHERAL_BLE_H

#include <ArduinoBLE.h>

void peripheralBleSetup();
void peripheralBleUpdate();
bool peripheralBleConnected();

bool peripheralWriteChunk(const uint8_t* d, int n);
void onReceive(const uint8_t* d, int n);

#endif