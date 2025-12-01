#ifndef SELECTOR_H
#define SELECTOR_H
#include <vector>
#include "problem.h"
#include "validator.h"

// Base class for selecting problems
class Selector {
public:
    virtual ~Selector() {}
    virtual std::vector<TopicDifficultyProblem> selectProblems(
        std::vector<TopicDifficultyProblem> bank,
        int numProblems,
        Validator* validator) = 0;
};

// The current "shuffle until valid" algorithm
class ShuffleSelector : public Selector {
public:
    std::vector<TopicDifficultyProblem> selectProblems(
        std::vector<TopicDifficultyProblem> bank,
        int numProblems,
        Validator* validator);
};

class GreedySelector {
public:
    std::vector<TopicAuthorLengthProblem> selectProblems(
        std::vector<TopicAuthorLengthProblem> bank,
        int numProblems,
        TopicAuthorLengthValidator* validator);
};

#endif
