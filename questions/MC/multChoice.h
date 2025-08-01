#ifndef H_MULTCHOICE
#define H_MULTCHOICE

#include "../question.h"
#include <string>
#include <vector>
#include <set>

class MultChoiceQuestion : public Question {
private:
    std::string mQuestionText;
    std::vector<std::string> mChoices;
    std::set<int> mCorrectIndex; //now multiple to include multiple correct answers.
    
public:
    MultChoiceQuestion(std::string txt,std::vector<std::string> choices, std::set<int> correctIndex);
    
    // Overridden methods
    std::string getQuestion() const override;
    std::vector<std::string> getChoices() const override;
    bool isCorrect(int userIndex) const override;
    std::string getAnswer() const override;
    std::set<int> getCorrectIndex() const { return mCorrectIndex; }
};

#endif