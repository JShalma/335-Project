#include "Question.h"
#include <ArduinoJson.h>
#include "data.h"

Question getQuestionFromJSON(int id){
  char key[12];
  itoa(id, key, 10);

  JsonDocument filter;
  filter[key] = true;

  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, jsonData, DeserializationOption::Filter(filter));

  if (error) {
    Serial.print("Parse failed: ");
    Serial.println(error.c_str());
    // return {5, ""};
  }

  JsonObject entry = doc[key];
  // const char* fullQuestion = entry["full_question"] | "Missing question";
  std::string optionA     = entry["option_a"]      | "Missing A";
  std::string optionB     = entry["option_b"]      | "Missing B";
  // std::string options  = { optionA, optionB}
  Serial.print("A: "); Serial.println(optionA.c_str());
  Serial.print("B: "); Serial.println(optionB.c_str());
  return {id, {optionA, optionB} };
}