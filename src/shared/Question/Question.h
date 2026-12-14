#ifndef QUESTION_H
#define QUESTION_H
#include <string>

struct Question {
  int id;
  std::string options[2];
};

Question getQuestionFromJSON(int id);

#endif