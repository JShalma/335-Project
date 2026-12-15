#ifndef DISPLAY_H
#define DISPLAY_H
#include <string>

  bool beginDisplay();
  void displayMessage(const char* message);
  void displayQuestion(const std::string (&options)[2], int selected);
  void displayClear();

#endif