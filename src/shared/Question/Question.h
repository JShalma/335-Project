#ifndef QUESTION_H
#define QUESTION_H
#include <string>

struct Question {
  int id;
  std::string option_a;
  std::string option_b;
};

Question getQuestionFromJSON(int id);

#endif