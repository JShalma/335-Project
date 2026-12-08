#include "CentralBLE.h"
#include "../shared/MessageHandler/MessageHandler.h"
#include "../shared/Settings.h"

BLEDevice peer;
BLECharacteristic centerCommandCharacteristic, centralEventCharacteristic;
bool linked = false;

bool CentralBLE::bleConnected(){ 
  // Serial.println("Central connected");
  return linked; 
}

bool CentralBLE::bleWriteChunk(const uint8_t *d, int n){ 
  if(!linked) return false;
  // return centerCommandCharacteristic.writeValue(d, n, false); 
  return centerCommandCharacteristic.writeValue(d, n);
}

void CentralBLE::bleSetup(){ 
  // if (!BLE.begin()) {
  //   Serial.println("Failed to initialize BLE!");
  //   while (1);
  // }
  // Serial.println("Central BLE initialized!");
  // BLE.scanForUuid(U(1)); 
  Serial.println("Starting central BLE...");

  if (!BLE.begin()) {
    Serial.println("BLE initialization FAILED!");

    while (1) {
      digitalWrite(LED_BUILTIN, HIGH);
      delay(500);
      digitalWrite(LED_BUILTIN, LOW);
      delay(500);
    }
  }

  Serial.println("Central BLE initialized!");

  BLE.scanForUuid(U(1));

  Serial.println("Scanning for peripheral...");
}

void CentralBLE::bleUpdate(){
  // BLE.poll();

  // if (linked) {
  //   if (peer.connected()) {
  //     if (centralEventCharacteristic.valueUpdated()) onReceive(centralEventCharacteristic.value(), centralEventCharacteristic.valueLength());
  //     return;
  //   }
  //   linked = false;
  //   digitalWrite(LED_BUILTIN, LOW);
  //   BLE.scanForUuid(U(1));
  //   return;
  // }


  // BLEDevice p = BLE.available();
  // if (!p) return;
  // BLE.stopScan();

  BLE.poll();

  if (linked) {
    if (peer.connected()) {
      if (centralEventCharacteristic.valueUpdated()) {
        Serial.println("Notification received!");

        onReceive(
          centralEventCharacteristic.value(),
          centralEventCharacteristic.valueLength()
        );
      }
      return;
    }

    Serial.println("Disconnected!");

    linked = false;
    digitalWrite(LED_BUILTIN, LOW);
    BLE.scanForUuid(U(1));
    return;
  }

  BLEDevice p = BLE.available();

  if (!p) return;

  Serial.println("Peripheral discovered!");


  // Note: connect/discover block briefly (ArduinoBLE has no async version), but only once per connection
  // if (p.connect() && p.discoverAttributes()) {
  //   centerCommandCharacteristic = p.characteristic(U(2));
  //   centralEventCharacteristic = p.characteristic(U(3));
  //   if (centerCommandCharacteristic && centralEventCharacteristic && centralEventCharacteristic.subscribe()) {
  //     peer = p;
  //     linked = true;
  //     digitalWrite(LED_BUILTIN, HIGH);
  //     return;
  //   }
  // }
  // p.disconnect();
  // BLE.scanForUuid(U(1));
  Serial.println("Attempting connection...");

if (!p.connect()) {
    Serial.println("Connection FAILED!");
    BLE.scanForUuid(U(1));
    return;
}

Serial.println("Connected to peripheral!");

// if (!p.discoverAttributes()) {
//     Serial.println("Attribute discovery FAILED!");
//     p.disconnect();
//     BLE.scanForUuid(U(1));
//     return;
// }
if (!p.discoverAttributes()) {
    Serial.println("Attribute discovery FAILED!");

    Serial.print("Connected status: ");
    Serial.println(p.connected());

    Serial.print("Peripheral name: ");
    Serial.println(p.deviceName());

    p.disconnect();
    BLE.scanForUuid(U(1));
    return;
}

Serial.println("Attributes discovered!");

centerCommandCharacteristic = p.characteristic(U(2));
centralEventCharacteristic = p.characteristic(U(3));

if (!centerCommandCharacteristic) {
    Serial.println("Command characteristic NOT FOUND!");
}

if (!centralEventCharacteristic) {
    Serial.println("Event characteristic NOT FOUND!");
}

if (centerCommandCharacteristic &&
    centralEventCharacteristic) {

    Serial.println("Both characteristics found!");

    if (centralEventCharacteristic.subscribe()) {
        Serial.println("Successfully subscribed!");

        peer = p;
        linked = true;

        digitalWrite(LED_BUILTIN, HIGH);
        return;
    }

    Serial.println("Subscription FAILED!");
}

p.disconnect();
BLE.scanForUuid(U(1));
}