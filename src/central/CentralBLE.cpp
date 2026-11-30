#include "CentralBLE.h"
#include "../shared/MessageHandler/MessageHandler.h"
#include "../shared/Settings.h"

BLEDevice peer;
BLECharacteristic centerCommandCharacteristic, centralEventCharacteristic;
bool linked = false;

bool CentralBLE::centralConnected(){ 
  return linked; 
}

bool CentralBLE::centralWriteChunk(const uint8_t *d, int n){ 
  if(!linked) return false;
  return centerCommandCharacteristic.writeValue(d, n, false); 
}

void CentralBLE::centralSetup(){ 
  BLE.scanForUuid(U(1)); 
}

void CentralBLE::centralUpdate(){
  BLE.poll();

  if (linked) {
    if (peer.connected()) {
      if (centralEventCharacteristic.valueUpdated()) onReceive(centralEventCharacteristic.value(), centralEventCharacteristic.valueLength());
      return;
    }
    linked = false;
    digitalWrite(LED_BUILTIN, LOW);
    BLE.scanForUuid(U(1));
    return;
  }


  BLEDevice p = BLE.available();
  if (!p) return;
  BLE.stopScan();


  // Note: connect/discover block briefly (ArduinoBLE has no async version), but only once per connection
  if (p.connect() && p.discoverAttributes()) {
    centerCommandCharacteristic = p.characteristic(U(2));
    centralEventCharacteristic = p.characteristic(U(3));
    if (centerCommandCharacteristic && centralEventCharacteristic && centralEventCharacteristic.subscribe()) {
      peer = p;
      linked = true;
      digitalWrite(LED_BUILTIN, HIGH);
      return;
    }
  }
  p.disconnect();
  BLE.scanForUuid(U(1));
}