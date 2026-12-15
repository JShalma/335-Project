#include <string>
#include "Display.h"

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

Adafruit_SSD1306 oled(128, 64, &Wire, -1);

bool beginDisplay()
{
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    Serial.println("OLED Failed");
    return false;
  }
  oled.setRotation(2);
  oled.clearDisplay();
  oled.display();
  return true;
}



void displayQuestion(const std::string (&options)[2], int selected){
    std::string message = "Would you rather?";

    std::string questionIdentifiers[] = {"A)", "B)"};
    // std::string option_a = "A) " + std::string(options[0]);


  oled.clearDisplay();

  oled.setTextSize(1);
  oled.setTextWrap(true);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0, 0);


    oled.println(message.c_str());
    for(int i = 0; i < 2; i++){
      
      std::string option = questionIdentifiers[i] + std::string(options[i]);
      if(i == selected){
        oled.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
      }
      oled.println(option.c_str());
      oled.setTextColor(SSD1306_WHITE);

    }
    // oled.println(option_b.c_str());


  oled.display();
}


void displayMessage(const char *message)
{

  oled.clearDisplay();

  oled.setTextSize(1);
  oled.setTextWrap(true);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0, 0);

  oled.println(message);

  oled.display();
}

void clearDisplay()
{
  oled.clearDisplay();
  oled.display();
}