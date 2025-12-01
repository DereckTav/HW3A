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
std::string BANK = "math_problems.tex";

// Filename for the created test
std::string FILENAME = "fancy_author_test.tex";

// Constraints on the problem choice.
int NUM_PROBLEMS = 10; // The test must have 20 problems.
int MIN_PER_TOPIC = 1;     // 1-2 problems per topic
int MAX_PER_TOPIC = 2;
int MIN_PER_AUTHOR = 1;    // 1-2 problems per author
int MAX_PER_AUTHOR = 2;
int MIN_LONG = 3;          // 3-4 long problems
int MAX_LONG = 4;

// tex files to include in the test file
// Using questions_tex_header.tex for the version that can switch between test/answer key
std::string TEX_HEADER = "fancy_tex_header.tex";
std::string CONTENT_HEADER = "fancy_content_header.tex";

// ****************************************************************************

int main() {
    // Read in problem list
    std::vector<TopicAuthorLengthProblem> bank = TopicAuthorLengthProblem::problemList(BANK);

    // Extract topics and authors
    std::set<std::string> topics;
    std::set<std::string> authors;
    for (const TopicAuthorLengthProblem& p : bank) {
        topics.insert(p.getTopic());
        authors.insert(p.getAuthor());
    }

    // Create validator
    TopicAuthorLengthValidator validator(MIN_PER_TOPIC, MAX_PER_TOPIC,
                                          MIN_PER_AUTHOR, MAX_PER_AUTHOR,
                                          MIN_LONG, MAX_LONG,
                                          topics, authors);

    // Create selector (using greedy algorithm)
    GreedySelector selector;

    // Select problems
    std::vector<TopicAuthorLengthProblem> test = selector.selectProblems(bank, NUM_PROBLEMS, &validator);

    // Create writer
    FancyWriterForAuthorProblems FancyWriterForAuthorProblems(TEX_HEADER, CONTENT_HEADER, TITLE, NUM_PROBLEMS);

    // Write the test
    FancyWriterForAuthorProblems.writeTest(test, FILENAME);

    return 0;
}