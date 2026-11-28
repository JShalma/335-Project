#include "CentralBLE.h"
#include "../shared/MessageHandler/MessageHandler.h"
#include "../shared/Settings.h"

BLEDevice peer;
BLECharacteristic centralRxChar, centralTxChar;
bool linked = false;

bool centralBleConnected() { 
  return linked; 
}

bool centralWriteChunk(const uint8_t* d, int n) { 
  if(!linked) return false;
  return centralRxChar.writeValue(d, n, false); 
}

void centralBleSetup() { 
  BLE.scanForUuid(U(1)); 
}

void centralBleUpdate() {
  BLE.poll();

  if (linked) {
    if (peer.connected()) {
      if (centralTxChar.valueUpdated()) onReceive(centralTxChar.value(), centralTxChar.valueLength());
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
    centralRxChar = p.characteristic(U(2));
    centralTxChar = p.characteristic(U(3));
    if (centralRxChar && centralTxChar && centralTxChar.subscribe()) {
      peer = p;
      linked = true;
      digitalWrite(LED_BUILTIN, HIGH);
      return;
    }
  }
  p.disconnect();
  BLE.scanForUuid(U(1));
}