#include "multChoice.h"

MultChoiceQuestion::MultChoiceQuestion(std::string txt, std::vector<std::string> choices, std::set<int> correctIndex) : 
mQuestionText(std::move(txt)), mChoices(std::move(choices)), mCorrectIndex(correctIndex) {}

std::string MultChoiceQuestion::getQuestion() const {
    return mQuestionText;
}

std::vector<std::string> MultChoiceQuestion::getChoices() const {
    return mChoices;
}

bool MultChoiceQuestion::isCorrect(int userIndex) const {
    return mCorrectIndex.count(userIndex) > 0;
}

std::string MultChoiceQuestion::getAnswer() const {
    return mChoices[*mCorrectIndex.begin()];
}