#include "results.h"
#include <fstream> 

void Results::setScore(const std::string& setName, int score) {
    auto it = mScores.find(setName);
    if (it == mScores.end() || score > it->second) {
        mScores[setName] = score;
    }
}

int Results::getScore(const std::string & setName) const {
    auto it = mScores.find(setName);
    if (it != mScores.end()) {
        return it->second;
    }
    return 0; // Return 0 if the score for the set is not found
}

bool Results::saveToFile(const std::string & filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {return false;}
    for(const auto& [set, score]: mScores) {
        file << set << " " << score << "\n";
    }
    return true;
}

void Results::clearScore() {
    mScores.clear();
}

bool Results::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;
    clearScore();
    std::string set;
    int score;
    while (file >> set >> score) {
        mScores[set] = score;
    }
    return true;
}

