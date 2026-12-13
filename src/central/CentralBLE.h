#ifndef CENTRAL_BLE_H
#define CENTRAL_BLE_H

#include <ArduinoBLE.h>
#include <stdint.h>
#include <arduino.h>

class CentralBLE{
  public:
  void bleSetup();
  void bleUpdate();
  bool bleConnected();
  bool bleWriteChunk(const uint8_t* d, int n);
  unsigned long peripheralShakenTimeStamp = 0;
  bool peripheralShaken = false;
  void onReceive(const uint8_t* data, int length);
};

extern CentralBLE bleObj;
#endif