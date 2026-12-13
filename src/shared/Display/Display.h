#ifndef DISPLAY_H
#define DISPLAY_H
#include <string>

  bool beginDisplay();
  void displayMessage(const char* message);
  void displayQuestion(const std::string& optionA, const std::string& optionB);
  void displayClear();

#endif