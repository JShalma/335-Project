#include "Display.h"

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <string>
  
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

bool beginDisplay(){
  if(!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)){
    Serial.println("OLED Failed");
    return false;
  }
  oled.setRotation(2);
  return true;
}

void displayQuestion(const char* optionA, const char* optionB){
    std::string message = "Would you rather " + std::string(optionA) + " or " + optionB + "?";

    oled.clearDisplay();

    oled.setTextSize(1);
    oled.setTextColor(SSD1306_WHITE);
    oled.setCursor(0, 0);

    oled.print(message.c_str());
    oled.display(); 
}

void clearDisplay(){
  oled.clearDisplay();
  oled.display();
}