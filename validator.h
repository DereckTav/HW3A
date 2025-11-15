#ifndef VALIDATOR_H
#define VALIDATOR_H
#include <vector>
#include <set>
#include "problem.h"

class Validator {
public:
    virtual ~Validator() {}
    virtual bool isValid(std::vector<TopicDifficultyProblem> test) = 0;
};

class TopicDifficultyValidator : public Validator {
private:
    int minTopic;
    int maxTopic;
    int minDifficulty;
    int maxDifficulty;
    std::set<std::string> topics;
public:
    TopicDifficultyValidator(int minT, int maxT, int minD, int maxD, std::set<std::string> t);
    bool isValid(std::vector<TopicDifficultyProblem> test);
};

#endif
