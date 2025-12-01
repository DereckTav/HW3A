#ifndef WRITER_H
#define WRITER_H
#include <string>
#include <vector>
#include <fstream>
#include "problem.h"

// Base class for writing tests
class Writer {
protected:
    std::string texHeader;
    std::string contentHeader;
public:
    Writer(std::string texH, std::string contentH);
    virtual ~Writer() {}
    virtual void writeTest(std::vector<TopicDifficultyProblem> test, std::string filename) {}
    virtual void writeTest(std::vector<TopicAuthorLengthProblem> test, std::string filename) {}
};

// Simple writer - blue book style
class SimpleWriter : public Writer {
private:
    std::string title;
public:
    SimpleWriter(std::string texH, std::string contentH, std::string t);
    void writeTest(std::vector<TopicDifficultyProblem> test, std::string filename) override;
};

// Fancy writer - show your work style  
class FancyWriter : public Writer {
private:
    std::string className;
    std::string term;
    std::string examNumber;
    std::string dayEve;
    std::string formLetter;
    std::string testTitle;
    int numProblems;
public:
    FancyWriter(std::string texH, std::string contentH, std::string cls, std::string trm,
                std::string exam, std::string time, std::string form, std::string title, int num);
    void writeTest(std::vector<TopicDifficultyProblem> test, std::string filename) override;
};

class FancyWriterForAuthorProblems : public Writer {
private:
    std::string className;
    std::string term;
    std::string examNumber;
    std::string dayEve;
    std::string formLetter;
    std::string testTitle;
    int numProblems;
public:
    FancyWriterForAuthorProblems(std::string texH, std::string contentH, std::string title, int num);
    void writeTest(std::vector<TopicAuthorLengthProblem> test, std::string filename) override;
};

#endif
