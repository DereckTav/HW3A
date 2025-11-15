#include <set>
#include "problem.h"
#include "validator.h"
#include "selector.h"
#include "writer.h"

// ****************************************************************************
// Configuration details

// Variable information to be printed on the test
std::string CLASS = "Arithmetic";
std::string TERM = "Fall 2025";
std::string EXAM = "925";
std::string TIME = "Day";
std::string TITLE = "Final Exam";
std::string FORM = "A";

// Source file for problem bank
std::string BANK = "arithmetic_problems.tex";

// Filename for the created test
std::string FILENAME = "fancy_test.tex";

// Constraints on the problem choice.
int NUM_PROBLEMS = 20; // The test must have 20 problems.
int MIN_TOPIC = 3; // Each topic must be covered
int MAX_TOPIC = 7; // by 3-7 problems.
int MIN_DIFFICULTY = 65; // Total difficulty (using the difficulty defined
int MAX_DIFFICULTY = 75; // in the problem bank) must be 65-75.

// tex files to include in the test file
std::string TEX_HEADER = "fancy_tex_header.tex";
std::string CONTENT_HEADER = "fancy_content_header.tex";

// ****************************************************************************

int main() {
    // Read in problem list
    std::vector<TopicDifficultyProblem> bank = TopicDifficultyProblem::problemList(BANK);

    // Figure out what topics we have
    std::set<std::string> topics;
    for (TopicDifficultyProblem p : bank) {
        topics.insert(p.getTopic());
    }

    // Create validator
    TopicDifficultyValidator validator(MIN_TOPIC, MAX_TOPIC, MIN_DIFFICULTY, MAX_DIFFICULTY, topics);

    // Create selector (using the shuffle algorithm)
    ShuffleSelector selector;

    // Select problems
    std::vector<TopicDifficultyProblem> test = selector.selectProblems(bank, NUM_PROBLEMS, &validator);

    // Create writer
    FancyWriter writer(TEX_HEADER, CONTENT_HEADER, CLASS, TERM, EXAM, TIME, FORM, TITLE, NUM_PROBLEMS);

    // Write the test
    writer.writeTest(test, FILENAME);

    return 0;
}
