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

TopicAuthorLengthValidator::TopicAuthorLengthValidator(
    int minT, int maxT, int minA, int maxA, int minL, int maxL, std::set<std::string> t, std::set<std::string> a)
: minPerTopic(minT), maxPerTopic(maxT), minPerAuthor(minA),
maxPerAuthor(maxA), minLongProblems(minL), maxLongProblems(maxL), topics(t), authors(a) {}

bool TopicAuthorLengthValidator::isValid(std::vector<TopicAuthorLengthProblem> test) {
    int longCount = 0;
    std::map<std::string, int> topicCounts;
    std::map<std::string, int> authorCounts;

    // Initialize counts
    for (std::string topic : topics) {
        topicCounts[topic] = 0;
    }
    for (std::string author : authors) {
        authorCounts[author] = 0;
    }

    // Calculate metrics
    for (const TopicAuthorLengthProblem& p : test) {
        if (p.getIsLong()) {
            longCount++;
        }
        topicCounts[p.getTopic()]++;
        authorCounts[p.getAuthor()]++;
    }

    // Check long problem count (3-4)
    if (longCount < minLongProblems || longCount > maxLongProblems) {
        return false;
    }

    // Check topic constraints (1-2 per topic)
    for (std::string topic : topics) {
        int count = topicCounts[topic];
        if (count < minPerTopic || count > maxPerTopic) {
            return false;
        }
    }

    // Check author constraints (1-2 per author)
    for (std::string author : authors) {
        int count = authorCounts[author];
        if (count < minPerAuthor || count > maxPerAuthor) {
            return false;
        }
    }

    return true;
}