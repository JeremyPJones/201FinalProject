#ifndef H_QUESTION
#define H_QUESTION

#include <string>
#include <vector>
using namespace std;

class Question{
private: 
    //COME BACK IF NEEDED 
public: 
    virtual ~Question() = default;

    virtual string getQuestion() const = 0;
    virtual vector<string> getChoices() const = 0;
    virtual bool isCorrect(int userIndex) const = 0;
    virtual string getAnswer() const = 0;
};

#endif