#include <set>
#include "problem.h"
#include "validator.h"
#include "selector.h"
#include "writer.h"

// ****************************************************************************
// Configuration details

// Title to be printed at the beginning of the test
std::string TITLE = "Arithmetic Test";

// Source file for problem bank
std::string BANK = "arithmetic_problems.tex";

// Filename for the created test
std::string FILENAME = "simple_test.tex";

// Constraints on the problem choice.
int NUM_PROBLEMS = 20; // The test must have 20 problems.
int MIN_TOPIC = 3; // Each topic must be covered
int MAX_TOPIC = 7; // by 3-7 problems.
int MIN_DIFFICULTY = 65; // Total difficulty (using the difficulty defined
int MAX_DIFFICULTY = 75; // in the problem bank) must be 65-75.

// tex files to include in the test file
std::string TEX_HEADER = "simple_tex_header.tex";
std::string CONTENT_HEADER = "simple_content_header.tex";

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
    SimpleWriter writer(TEX_HEADER, CONTENT_HEADER, TITLE);

    // Write the test
    writer.writeTest(test, FILENAME);

    return 0;
}
