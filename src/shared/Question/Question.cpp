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
  const char* optionA      = entry["option_a"]      | "Missing A";
  const char* optionB      = entry["option_b"]      | "Missing B";

  Serial.print("A: "); Serial.println(optionA);
  Serial.print("B: "); Serial.println(optionB);
  return {id, optionA, optionB};
}