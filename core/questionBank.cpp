#include "questionbank.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

void QuestionBank::addQuestion(const QuestionData& question) {
    mQuestions.push_back(make_shared<MultChoiceQuestion>(question.questionText, question.choices, question.mCorrectIndex));
}

bool QuestionBank::loadFromFile(const string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string questionText;
        std::vector<std::string> choices;

        std::getline(iss, questionText, '|');

        size_t pos = 0;
        while ((pos = questionText.find("\\n", pos)) != std::string::npos) {
            questionText.replace(pos, 2, "\n");
            pos += 1;
        }

        std::string choice;
        while (std::getline(iss, choice, '|')) {
            choices.push_back(choice);
        }

        if (!choices.empty()) {
            std::string correctField = choices.back();
            choices.pop_back();

            std::set<int> mCorrectIndex;
            std::istringstream correctIss(correctField);
            std::string idxStr;
            while (std::getline(correctIss, idxStr, ',')) {
                mCorrectIndex.insert(std::stoi(idxStr));
            }

            if (choices.size() < 2) {
                throw std::runtime_error("Not enough choices provided for question: " + questionText);
            }

            addQuestion(QuestionData{questionText, choices, mCorrectIndex, "", ""});
        } else {
            throw std::runtime_error("No correct index provided for question: " + questionText);
        }
    }

    file.close();
    return true;
}

bool QuestionBank::saveToFile(const string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    for (const auto& q : mQuestions) {
        auto mcq = dynamic_cast<MultChoiceQuestion*>(q.get());
        if (mcq) {
            file << mcq->getQuestion() << "|";
            const auto& choices = mcq->getChoices();
            for (const auto& choice : choices) {
                file << choice << "|";
            }
            file << mcq->getAnswer() << "\n";
        }
    }
    return true;
}