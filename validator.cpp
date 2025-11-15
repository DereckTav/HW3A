#include <map>
#include "validator.h"

TopicDifficultyValidator::TopicDifficultyValidator(int minT, int maxT, int minD, int maxD, std::set<std::string> t)
    : minTopic(minT), maxTopic(maxT), minDifficulty(minD), maxDifficulty(maxD), topics(t) {}

// same valid()
bool TopicDifficultyValidator::isValid(std::vector<TopicDifficultyProblem> test) {
    // Initialize metrics
    int difficulty = 0;
    std::map<std::string, int> topicCounts;
    for (std::string topic : topics) {
        topicCounts[topic] = 0;
    }

    // Calculate the metrics
    for (TopicDifficultyProblem p : test) {
        difficulty += p.getDifficulty();
        topicCounts[p.getTopic()] += 1;
    }

    // Check the metrics
    if (difficulty < minDifficulty || difficulty > maxDifficulty) {
        return false;
    }
    for (std::string topic : topics) {
        int count = topicCounts[topic];
        if (count < minTopic || count > maxTopic) {
            return false;
        }
    }
    return true;
}
