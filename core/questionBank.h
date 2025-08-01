#ifndef H_QUESTIONBANK
#define H_QUESTIONBANK
#include <vector>
#include <string>
#include <fstream>
#include <memory> 
#include <set>
#include "../questions/question.h"
#include "../questions/MC/multChoice.h"

using namespace std;

class QuestionBank {
private:
    vector<shared_ptr<Question>> mQuestions;
public: 
    struct QuestionData {
        string questionText;
        vector<string> choices;
        std::set<int> mCorrectIndex;
        string chapter;
        string subject;
    };

    bool loadFromFile(const string&filename);
    bool saveToFile(const string& filename) const;

    const vector<shared_ptr<Question>>& getQuestions() const { return mQuestions; }
    void addQuestion(const QuestionData& data);

    //clear method to clear stack
    void clear() { mQuestions.clear(); }

};

#endif