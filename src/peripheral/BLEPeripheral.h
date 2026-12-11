#ifndef BLE_PERIPHERAL_H
#define BLE_PERIPHERAL_H

#include <ArduinoBLE.h>
#include "../shared/State/LocalState.h"

class PeripheralBLE{
public:
  void bleSetup();
  void bleUpdate();
  bool bleConnected();
  bool bleWriteChunk(const uint8_t* d, int n);
  static uint8_t questionReceived;
};


// void peripheralBleSetup();
// void peripheralBleUpdate();
// bool peripheralBleConnected();

// void onReceive(const uint8_t* d, int n);
extern PeripheralBLE bleObj; 


#endif