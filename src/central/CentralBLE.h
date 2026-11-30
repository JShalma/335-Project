#ifndef CENTRAL_BLE_H
#define CENTRAL_BLE_H

#include <ArduinoBLE.h>
#include <stdint.h>

class CentralBLE{
  public:
  void centralSetup();
  void centralUpdate();
  bool centralConnected();

  bool centralWriteChunk(const uint8_t* d, int n);
  // void onReceive(const uint8_t* d, int n);
};

#endif