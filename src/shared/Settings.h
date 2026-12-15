#ifndef SETTINGS_H
#define SETTINGS_H

#define U(x) "6E40000" #x "-B5A3-F393-E0A9-E50E24DCCA9E" // Nordic UART UUIDs
#define CHUNK 20                                         // bytes per BLE packet (default MTU)

// #define LED_BUILTIN 2

#define IS_CENTRAL 0 // 0 = false, 1 = true

#include <stdint.h>
#include <string>

enum ButtonType
{
  BUTTON_UP,
  BUTTON_DOWN,
};

enum class MessageType : uint8_t
{
  SHAKE = 1,
  ANSWER_SUBMIT = 2,
  REVEAL_ANSWER = 3,
  REVEAL_ROUND_RESULT = 4,
  NEXT_ROUND = 5,
  NEXT_QUESTION = 6,
};


struct Question {
  int id;
  // std::string option_a;
  // std::string option_b;
  std::string options[2];
};

const int BUTTON_PINS[2] = { 11, 12 }; // 11 - left, 12 = right


const int BUZZER_PIN = 8;

const int QUESTIONS_PER_ROUND = 3;

#endif