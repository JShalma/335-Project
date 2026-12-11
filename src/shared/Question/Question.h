#ifndef QUESTION_H
#define QUESTION_H
// #include <string>

struct Question {
  int id;
  const char* option_a;
  const char* option_b;
};

Question getQuestionFromJSON(int id);

#endif