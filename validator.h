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

class TopicAuthorLengthValidator {
private:
    int minPerTopic;
    int maxPerTopic;
    int minPerAuthor;
    int maxPerAuthor;
    int minLongProblems;
    int maxLongProblems;
    std::set<std::string> topics;
    std::set<std::string> authors;
public:
    TopicAuthorLengthValidator(int minT, int maxT, int minA, int maxA, int minL, int maxL,
    std::set<std::string> t, std::set<std::string> a);
    bool isValid(std::vector<TopicAuthorLengthProblem> test);
};

#endif
