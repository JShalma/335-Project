#include "PeripheralBLE.h"
#include "../shared/Settings.h"
#include "../shared/MessageHandler/MessageHandler.h"

BLEService peripheralSvc(U(1));
BLECharacteristic peripheralRxChar(U(2), BLEWrite | BLEWriteWithoutResponse, CHUNK);
BLECharacteristic peripheralTxChar(U(3), BLENotify, CHUNK);

bool peripheralBleConnected() { 
  return BLE.connected() && peripheralTxChar.subscribed(); 
}
bool peripheralWriteChunk(const uint8_t* d, int n) { 
  return peripheralTxChar.writeValue(d, n); 
}

void peripheralBleSetup() {
  BLE.setLocalName("NanoBridge");
  BLE.setAdvertisedService(peripheralSvc);
  peripheralSvc.addCharacteristic(peripheralRxChar);
  peripheralSvc.addCharacteristic(peripheralTxChar);
  BLE.addService(peripheralSvc);
  peripheralRxChar.setEventHandler(BLEWritten, [](BLEDevice, BLECharacteristic c) { onReceive(c.value(), c.valueLength()); });
  BLE.setEventHandler(BLEDisconnected, [](BLEDevice) { BLE.advertise(); });
  BLE.advertise();
}

void peripheralBleUpdate() {
  BLE.poll();
  digitalWrite(LED_BUILTIN, BLE.connected());
}