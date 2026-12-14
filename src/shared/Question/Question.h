#ifndef QUESTION_H
#define QUESTION_H
#include <string>
#include "../Settings.h"

// struct Question {
//   int id;
//   // std::string option_a;
//   // std::string option_b;
//   std::string options[2];
// };

Question getQuestionFromJSON(int id);

#endif