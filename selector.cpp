#include <algorithm>
#include <random>
#include "selector.h"

// same as testProblem()
std::vector<TopicDifficultyProblem> ShuffleSelector::selectProblems(
    std::vector<TopicDifficultyProblem> bank,
    int numProblems,
    Validator* validator) {
    
    // Used for random generation
    std::random_device rd;
    std::mt19937 gen(rd());

    while (true) {
        std::shuffle(bank.begin(), bank.end(), gen);
        std::vector<TopicDifficultyProblem> testProblems(bank.begin(), bank.begin() + numProblems);
        if (validator->isValid(testProblems)) {
            return testProblems;
        }
    }
}
