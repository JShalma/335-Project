#ifndef SETTINGS_H
#define SETTINGS_H

#define U(x) "6E40000" #x "-B5A3-F393-E0A9-E50E24DCCA9E"  // Nordic UART UUIDs
#define CHUNK 20        // bytes per BLE packet (default MTU)

// #define LED_BUILTIN 2

#define IS_CENTRAL 0 // 0 = false, 1 = true

enum ButtonType {
  BUTTON_UP,
  BUTTON_DOWN,
  BUTTON_LEFT,
  BUTTON_RIGHT
};

const int BUTTON_PINS[3] = { 32, 4, 33 };

const int BUZZER_PIN = 13;

#endif