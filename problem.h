#ifndef PROBLEM_H
#define PROBLEM_H
#include <string>
#include <vector>

class Problem {
protected:
    std::string question;
    std::string answer;
public:
    Problem(std::string q, std::string a);
    virtual ~Problem() {}
    std::string getQuestion();
    std::string getAnswer();
};

class TopicDifficultyProblem : public Problem {
private:
    std::string topic;
    int difficulty;
public:
    TopicDifficultyProblem(std::string rawProblem);
    std::string getTopic();
    int getDifficulty();
    static std::vector<TopicDifficultyProblem> problemList(std::string filename);
};

class TopicAuthorLengthProblem : public Problem {
private:
    std::string topic;
    std::string author;
    bool isLong;
public:
    TopicAuthorLengthProblem(std::string rawProblem);
    std::string getTopic();
    std::string getAuthor();
    bool getIsLong();
    static std::vector<TopicAuthorLengthProblem> problemList(std::string filename);
};

#endif
