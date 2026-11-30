#include "BLEPeripheral.h"
#include "../shared/Settings.h"
#include "../shared/MessageHandler/MessageHandler.h"

BLEService gameService(U(1));

BLECharacteristic commandCharacteristic(U(2), BLEWrite, CHUNK);
BLECharacteristic eventCharacteristic(U(3), BLERead | BLENotify, CHUNK);


static DeviceState* state = nullptr;

void onCommandReceived(BLEDevice central, BLECharacteristic characteristic){
  // get command
  // get supplementary values
  const uint8_t* data = characteristic.value();
    Serial.print("Received: ");

    for (int i = 0; i < characteristic.valueLength(); i++) {
        Serial.print((char)data[i]);
    }

    Serial.println(); 
}

void PeripheralBLE::peripheralSetup(DeviceState& deviceState){
  state = &deviceState;
  BLE.begin();

  gameService.addCharacteristic(commandCharacteristic);
  gameService.addCharacteristic(eventCharacteristic);

  BLE.setAdvertisedService(gameService);
  BLE.addService(gameService);
  BLE.setEventHandler(BLEDisconnected, [](BLEDevice) { BLE.advertise(); });
  commandCharacteristic.setEventHandler(BLEWritten, onCommandReceived);
  // eventCharacteristic.writeValue(
  //   // more complex stuff
  // );
  BLE.advertise();
}

void PeripheralBLE::peripheralUpdate(){
  BLE.poll();
}

bool PeripheralBLE::peripheralConnected(){
  return BLE.connected() && eventCharacteristic.subscribed();
}

bool PeripheralBLE::peripheralWriteChunk(const uint8_t* d, int n) { 
  return eventCharacteristic.writeValue(d, n); 
}

// BLEService peripheralSvc(U(1));
// BLECharacteristic peripheralRxChar(U(2), BLEWrite | BLEWriteWithoutResponse, CHUNK);
// BLECharacteristic peripheralTxChar(U(3), BLENotify, CHUNK);

// bool peripheralBleConnected() { 
//   return BLE.connected() && peripheralTxChar.subscribed(); 
// }
// bool peripheralWriteChunk(const uint8_t* d, int n) { 
//   return peripheralTxChar.writeValue(d, n); 
// }

// void peripheralBleSetup() {
//   BLE.setLocalName("NanoBridge");
//   BLE.setAdvertisedService(peripheralSvc);
//   peripheralSvc.addCharacteristic(peripheralRxChar);
//   peripheralSvc.addCharacteristic(peripheralTxChar);
//   BLE.addService(peripheralSvc);
//   peripheralRxChar.setEventHandler(BLEWritten, [](BLEDevice, BLECharacteristic c) { onReceive(c.value(), c.valueLength()); });
//   BLE.setEventHandler(BLEDisconnected, [](BLEDevice) { BLE.advertise(); });
//   BLE.advertise();
// }

// void peripheralBleUpdate() {
//   BLE.poll();
//   digitalWrite(LED_BUILTIN, BLE.connected());
// }