
#include "BLEPeripheral.h"
#include "../shared/Settings.h"
#include "../shared/MessageHandler/MessageHandler.h"

BLEService gameService(U(1));

BLECharacteristic commandCharacteristic(
    U(2),
    BLEWrite,
    CHUNK,
    false
);

BLECharacteristic eventCharacteristic(
    U(3),
    BLERead | BLENotify,
    CHUNK,
    false
);

uint8_t PeripheralBLE::questionReceived = 0;

void onCommandReceived(
    BLEDevice central,
    BLECharacteristic characteristic
) {
    const uint8_t* data = characteristic.value();
    MessageType type = (MessageType)data[0]; 
    switch(type){
        case MessageType::REVEAL_ANSWER:{
            if (characteristic.valueLength() < 2) return;
            uint8_t answer = data[1];
            Serial.print("Received: Central's answer to question. Must reveal to the user: ");
            Serial.println(answer);
            break;
        }
        case MessageType::NEXT_QUESTION:{
            if (characteristic.valueLength() < 2) return;
            uint8_t answer = data[1];
            Serial.print("Received: Central's chosen question. Question Id: ");
            Serial.println(answer);
            PeripheralBLE::questionReceived = answer;
            break;
        }
    }
    // Serial.print("Received: ");

    // for (int i = 0; i < characteristic.valueLength(); i++) {
    //     Serial.print((char)data[i]);
    // }

    // Serial.println();
}


void PeripheralBLE::bleSetup() {

    Serial.println("Starting peripheral BLE...");

    if (!BLE.begin()) {
        Serial.println("Peripheral BLE initialization FAILED!");
        while (1);
    }

    // BLE.debug(Serial);

    Serial.println("Peripheral BLE initialized!");


    // Register characteristics
    gameService.addCharacteristic(commandCharacteristic);
    gameService.addCharacteristic(eventCharacteristic);

    BLE.setAdvertisedService(gameService);
    BLE.addService(gameService);


    // Connection event
    BLE.setEventHandler(BLEConnected, [](BLEDevice central) {
        Serial.println("CENTRAL CONNECTED!");
    });


    // Disconnection event
    BLE.setEventHandler(BLEDisconnected, [](BLEDevice central) {
        Serial.println("Central disconnected!");

        BLE.advertise();

        Serial.println("Advertising again!");
    });


    // Handle incoming commands
    commandCharacteristic.setEventHandler(
        BLEWritten,
        onCommandReceived
    );


    BLE.advertise();

    Serial.println("Peripheral advertising!");
}


void PeripheralBLE::bleUpdate() {
    BLE.poll();
}


bool PeripheralBLE::bleConnected() {
    return BLE.connected() && eventCharacteristic.subscribed();
}


bool PeripheralBLE::bleWriteChunk(const uint8_t* d, int n) {

    if (!eventCharacteristic.subscribed()) {
        return false;
    }

    return eventCharacteristic.writeValue(d, n);
}
