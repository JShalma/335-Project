#ifndef BLE_PERIPHERAL_H
#define BLE_PERIPHERAL_H

#include <ArduinoBLE.h>
#include "../shared/State/LocalState.h"

class PeripheralBLE{
public:
  void peripheralSetup(DeviceState& device);
  void peripheralUpdate();
  bool peripheralConnected();
  bool peripheralWriteChunk(const uint8_t* d, int n);
};
// void peripheralBleSetup();
// void peripheralBleUpdate();
// bool peripheralBleConnected();

// void onReceive(const uint8_t* d, int n);

#endif