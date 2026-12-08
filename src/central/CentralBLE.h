#ifndef CENTRAL_BLE_H
#define CENTRAL_BLE_H

#include <ArduinoBLE.h>
#include <stdint.h>

class CentralBLE{
  public:
  void bleSetup();
  void bleUpdate();
  bool bleConnected();

  bool bleWriteChunk(const uint8_t* d, int n);
  // void onReceive(const uint8_t* d, int n);
};

extern CentralBLE bleObj;
#endif