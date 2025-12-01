#include <iostream>
#include <algorithm>
#include "writer.h"


Writer::Writer(std::string texH, std::string contentH) 
    : texHeader(texH), contentHeader(contentH) {}

// same as simple test gen
SimpleWriter::SimpleWriter(std::string texH, std::string contentH, std::string t)
    : Writer(texH, contentH), title(t) {}

void SimpleWriter::writeTest(std::vector<TopicDifficultyProblem> test, std::string filename) {
    std::ofstream outputFile(filename);
    if (!outputFile.is_open()) {
        std::cerr << "Unable to open file." << std::endl;
        return;
    }

    // Write the header to the file
    outputFile << "\\input{" << texHeader << "}\n";
    outputFile << "\\newcommand{\\testtitle}{" << title << "}\n";
    outputFile << "\\input{" << contentHeader << "}\n";

    // Write the problems to the file
    for (TopicDifficultyProblem problem : test) {
        outputFile << "\\item " << problem.getQuestion() << "\n";
    }

    // End the file
    outputFile << "\\end{enumerate}\n\\end{document}";
    outputFile.close();
}

FancyWriterForAuthorProblems::FancyWriterForAuthorProblems(std::string texH, std::string contentH,
    std::string title, int num)
    : Writer(texH, contentH), testTitle(title), numProblems(num) {}

void FancyWriterForAuthorProblems::writeTest(std::vector<TopicAuthorLengthProblem> test, std::string filename) {
    std::ofstream outputFile(filename);
    if (!outputFile.is_open()) {
        std::cerr << "Unable to open file." << std::endl;
        return;
    }

    std::sort(test.begin(), test.end(),
        [](TopicAuthorLengthProblem &a, TopicAuthorLengthProblem &b) {
        return !a.getIsLong() && b.getIsLong();
    });

    outputFile << "\\input{" << texHeader << "}\n";

    outputFile << "\\newcommand{\\class}{" << className << "}\n";
    outputFile << "\\newcommand{\\term}{" << term << "}\n";
    outputFile << "\\newcommand{\\examno}{" << examNumber << "}\n";
    outputFile << "\\newcommand{\\dayeve}{" << dayEve << "}\n";
    outputFile << "\\newcommand{\\formletter}{" << formLetter << "}\n";
    outputFile << "\\newcommand{\\numproblems}{" << numProblems << " }\n";
    outputFile << "\\newcommand{\\testtitle}{" << testTitle << "}\n";

    outputFile << "\\input{" << contentHeader << "}\n";

    int problem_number = 1;
    int short_problem_count = 0;
    for (TopicAuthorLengthProblem problem : test) {
        if (!problem.getIsLong()) {
            // Short problem handling
            short_problem_count++;
            if (short_problem_count % 2 == 1) {
                outputFile << "\\pagebreak\n\n";
            } else {
                outputFile << "\\vspace{350pt}\n\n";
            }
        } else {
            // Long problem handling - always gets its own page
            outputFile << "\\pagebreak\n\n";
        }

        outputFile << "\\item\\begin{tabular}[t]{p{5in} p{.3in} p{.8in}}\n";
        outputFile << problem.getQuestion();
        outputFile << "& & \\arabic{enumi}.\\hrulefill\n\\end{tabular}\n";
        problem_number += 1;
    }

    outputFile << "\\end{enumerate}\n\\end{document}";
    outputFile.close();
}

// same as fancy test gen
FancyWriter::FancyWriter(std::string texH, std::string contentH, std::string cls, std::string trm,
                         std::string exam, std::string time, std::string form, std::string title, int num)
    : Writer(texH, contentH), className(cls), term(trm), examNumber(exam), 
      dayEve(time), formLetter(form), testTitle(title), numProblems(num) {}

void FancyWriter::writeTest(std::vector<TopicDifficultyProblem> test, std::string filename) {
    std::ofstream outputFile(filename);
    if (!outputFile.is_open()) {
        std::cerr << "Unable to open file." << std::endl;
        return;
    }

    // Write the tex header to the file
    outputFile << "\\input{" << texHeader << "}\n";

    // Include the manually-entered information
    outputFile << "\\newcommand{\\class}{" << className << "}\n";
    outputFile << "\\newcommand{\\term}{" << term << "}\n";
    outputFile << "\\newcommand{\\examno}{" << examNumber << "}\n";
    outputFile << "\\newcommand{\\dayeve}{" << dayEve << "}\n";
    outputFile << "\\newcommand{\\formletter}{" << formLetter << "}\n";
    outputFile << "\\newcommand{\\numproblems}{" << numProblems << " }\n";
    outputFile << "\\newcommand{\\testtitle}{" << testTitle << "}\n";

    // Write the content header to the file
    outputFile << "\\input{" << contentHeader << "}\n";

    // Write the problems to the file
    int problem_number = 1;
    for (TopicDifficultyProblem problem : test) {
        if (problem_number % 2 == 1) {       // Start a new page before
            outputFile << "\\pagebreak\n\n"; // each odd-numbered problem
        } else {                                 // Insert blank space before
            outputFile << "\\vspace{350pt}\n\n"; // each even-numbered problem
        }
        outputFile << "\\item\\begin{tabular}[t]{p{5in} p{.3in} p{.8in}}\n";
        outputFile << problem.getQuestion();
        outputFile << "& & \\arabic{enumi}.\\hrulefill\n\\end{tabular}\n";
        problem_number += 1;
    }

    // End the file
    outputFile << "\\end{enumerate}\n\\end{document}";
    outputFile.close();
}
