#ifndef H_RESULTS
#define H_RESULTS
#include <string>
#include <unordered_map>

//class to manage scores for different subjects
class Results { 
private: 
    std::unordered_map<std::string, int> mScores; //Mapping scores from each set to the score
public:
    Results() = default;

    void setScore(const std::string & setName, int score);
    int getScore(const std::string & setName) const;
    void clearScore();
    bool saveToFile(const std::string & filename) const;
    bool loadFromFile(const std::string & filename);
};

#endif // H_RESULTS