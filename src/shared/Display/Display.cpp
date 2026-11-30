#include "Display.h"

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
  
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

bool beginDisplay(){
  if(!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)){
    Serial.println("OLED Failed");
    return false;
  }
  return true;
}

void displayQuestion(const char* message){
    oled.clearDisplay();

    oled.setTextSize(1);
    oled.setTextColor(SSD1306_WHITE);
    oled.setCursor(0, 0);

    oled.print(message);

    oled.display(); 
}

void clearDisplay(){
  oled.clearDisplay();
  oled.display();
}