#include "CentralBLE.h"
#include "../shared/Settings.h"
#include "../shared/State/LocalState.h"

BLEDevice peer;

BLECharacteristic centerCommandCharacteristic;
BLECharacteristic centralEventCharacteristic;

bool linked = false;

void CentralBLE::onReceive(const uint8_t* data, int length) {
    MessageType type = (MessageType)data[0];
    switch(type){
        case MessageType::SHAKE:
            Serial.println("Received: Peripheral Shook!");
            peripheralShaken = true;
            peripheralShakenTimeStamp = millis();
            break;
        case MessageType::ANSWER_SUBMIT: {
            if(length < 2) return;
            uint8_t answer = data[1];
            Serial.println("Received: Peripheral's answer to question");
            Serial.println(answer);
            localState.recordOtherAnswer(answer);
            break;
        }
        case MessageType::GUESS_SUBMIT: {
            if(length < 2) return;
            Serial.println("Received: Peripheral's guess");
            Serial.println(data[1]);
            localState.recordOtherGuess(data[1]);
            break;
        }
        default:
            Serial.println("Unknown message type!");
            break;
    }
    Serial.println();
}


bool CentralBLE::bleConnected() {
  return linked;
}

bool CentralBLE::bleWriteChunk(const uint8_t* d, int n) {
  if (!linked || !peer.connected()) {
    return false;
  }
  return centerCommandCharacteristic.writeValue(d, n);
}

void CentralBLE::bleSetup() {
  Serial.println("Starting central BLE...");
  if (!BLE.begin()) {
    Serial.println("BLE initialization FAILED!");
    while (1);
  }
  Serial.println("Central BLE initialized!");
  BLE.scanForUuid(U(1));
  Serial.println("Scanning for peripheral...");
}

void CentralBLE::bleUpdate() {
  BLE.poll();
  // If already connected, listen for notifications
  if (linked) {
    if (peer.connected()) {
      if (centralEventCharacteristic.valueUpdated()) {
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

  // Look for a peripheral
  BLEDevice p = BLE.available();
  if (!p) {
    return;
  }

  Serial.println("Peripheral discovered!");
  BLE.stopScan();
  // Connect
  Serial.println("Attempting connection...");

  if (!p.connect()) {
    Serial.println("Connection FAILED!");
    BLE.scanForUuid(U(1));
    return;
  }

  Serial.println("Connected to peripheral!");

  // Discover attributes
  Serial.println("Discovering attributes...");

  if (!p.discoverAttributes()) {
    Serial.println("Attribute discovery FAILED!");
    p.disconnect();
    BLE.scanForUuid(U(1));
    return;
  }

  Serial.println("Attributes discovered!");

  // Retrieve the service
  BLEService service = p.service(U(1));

  if (!service) {
    Serial.println("Service NOT FOUND!");
    p.disconnect();
    BLE.scanForUuid(U(1));
    return;
  }

  Serial.println("Service FOUND!");

  // Retrieve both characteristics through the service
  centerCommandCharacteristic = service.characteristic(U(2));
  centralEventCharacteristic = service.characteristic(U(3));

  if (!centerCommandCharacteristic) {
    Serial.println("Command characteristic NOT FOUND!");
  }

  if (!centralEventCharacteristic) {
    Serial.println("Event characteristic NOT FOUND!");
  }

  if (!centerCommandCharacteristic ||
      !centralEventCharacteristic) {

    Serial.println("CHARACTERISTIC LOOKUP FAILED!");
    p.disconnect();
    BLE.scanForUuid(U(1));
    return;
  }

  Serial.println("Both characteristics found!");

  // Subscribe to notifications
  if (!centralEventCharacteristic.subscribe()) {
    Serial.println("SUBSCRIPTION FAILED!");
    p.disconnect();
    BLE.scanForUuid(U(1));
    return;
  }

  Serial.println("Successfully subscribed!");

  // Only now is the connection fully ready
  peer = p;
  linked = true;
  digitalWrite(LED_BUILTIN, HIGH);
  Serial.println("Central BLE ready!");
}
