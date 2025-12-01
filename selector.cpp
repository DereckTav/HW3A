#include <algorithm>
#include <random>
#include <map>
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

std::vector<TopicAuthorLengthProblem> GreedySelector::selectProblems(
    std::vector<TopicAuthorLengthProblem> bank,
    int numProblems,
    TopicAuthorLengthValidator* validator) {

    std::random_device rd;
    std::mt19937 gen(rd());

    while (true) {
        // Shuffle the entire problem bank
        std::shuffle(bank.begin(), bank.end(), gen);

        std::vector<TopicAuthorLengthProblem> testProblems;
        std::map<std::string, int> topicCounts;
        std::map<std::string, int> authorCounts;
        int longCount = 0;

        // Greedy selection: add problems that don't exceed max
        for (TopicAuthorLengthProblem& problem : bank) {
            bool canAdd = true;

            // Check if adding would exceed author maximum (2)
            if (authorCounts[problem.getAuthor()] >= 2) {
                canAdd = false;
            }

            // Check if adding would exceed topic maximum (2)
            if (topicCounts[problem.getTopic()] >= 2) {
                canAdd = false;
            }

            // Check if adding would exceed long problem maximum (4)
            if (problem.getIsLong() && longCount >= 4) {
                canAdd = false;
            }

            if (canAdd) {
                testProblems.push_back(problem);
                topicCounts[problem.getTopic()]++;
                authorCounts[problem.getAuthor()]++;
                if (problem.getIsLong()) {
                    longCount++;
                }

                // Stop when we have enough problems
                if (testProblems.size() == numProblems) {
                    break;
                }
            }
        }

        // Check if test is valid (meets all minimums)
        if (testProblems.size() == numProblems && validator->isValid(testProblems)) {
            return testProblems;
        }
    }
}