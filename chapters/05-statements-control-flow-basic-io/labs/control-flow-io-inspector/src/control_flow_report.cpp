#include "chapter05/control_flow_report.hpp"

#include <ios>
#include <istream>
#include <ostream>
#include <sstream>
#include <string>

namespace chapter05 {
namespace {

std::string classifyScoreWithIf(int score)
{
    if (score >= 90) {
        return "excellent";
    }

    if (score >= 80) {
        return "strong";
    }

    if (score >= 70) {
        return "developing";
    }

    return "needs practice";
}

std::string classifyGradeWithSwitch(char gradeCode)
{
    switch (gradeCode) {
    case 'A':
        return "grade A";
    case 'B':
        return "grade B";
    case 'C':
        return "grade C";
    default:
        return "unlisted grade";
    }
}

} // namespace

ControlFlowReport buildControlFlowReport(std::istream& inputStream)
{
    int score{};
    int attempts{};
    char gradeCode{};
    const bool inputSucceeded{static_cast<bool>(inputStream >> score >> attempts >> gradeCode)};

    std::istringstream failingInput{"not-a-number"};
    int failedValue{};
    const bool failureDetected{!(failingInput >> failedValue)};

    std::string ifClassification{"input unavailable"};
    std::string switchClassification{"input unavailable"};
    if (inputSucceeded) {
        ifClassification = classifyScoreWithIf(score);
        switchClassification = classifyGradeWithSwitch(gradeCode);
    }

    int whileIterations{};
    int whileCounter{};
    while (whileCounter < attempts) {
        ++whileIterations;
        ++whileCounter;
    }

    int doWhileIterations{};
    int doWhileCounter{};
    do {
        ++doWhileIterations;
        ++doWhileCounter;
    } while (doWhileCounter < 1);

    int forSum{};
    for (int number{1}; number <= 4; ++number) {
        forSum += number;
    }

    int continueSkippedCount{};
    int breakStoppedAt{};
    for (int value{1}; value <= 6; ++value) {
        if (value == 2 || value == 4) {
            ++continueSkippedCount;
            continue;
        }

        if (value > attempts) {
            breakStoppedAt = value;
            break;
        }
    }

    if (breakStoppedAt == 0) {
        breakStoppedAt = 7;
    }

    return ControlFlowReport{
        score,
        attempts,
        gradeCode,
        inputSucceeded,
        failureDetected,
        ifClassification,
        switchClassification,
        whileIterations,
        doWhileIterations,
        forSum,
        continueSkippedCount,
        breakStoppedAt,
        "std::cout receives formatted fields from the report object.",
        "std::istringstream supplies deterministic input through the same extraction interface as std::cin.",
        "The failed extraction sets the stream failure state and makes the checked expression false."
    };
}

void printControlFlowReport(std::ostream& outputStream, const ControlFlowReport& report)
{
    outputStream << std::boolalpha;
    outputStream << "Chapter 5 control-flow and I/O report\n";
    outputStream << "Input succeeded: " << report.inputSucceeded << '\n';
    outputStream << "Input score: " << report.inputScore << '\n';
    outputStream << "Input attempts: " << report.inputAttempts << '\n';
    outputStream << "Input grade code: " << report.inputGradeCode << '\n';
    outputStream << "if classification: " << report.ifClassification << '\n';
    outputStream << "switch classification: " << report.switchClassification << '\n';
    outputStream << "while iterations: " << report.whileIterations << '\n';
    outputStream << "do-while iterations: " << report.doWhileIterations << '\n';
    outputStream << "for sum: " << report.forSum << '\n';
    outputStream << "continue skipped count: " << report.continueSkippedCount << '\n';
    outputStream << "break stopped at: " << report.breakStoppedAt << '\n';
    outputStream << "Failure detected: " << report.failureDetected << '\n';
    outputStream << "Output note: " << report.outputNote << '\n';
    outputStream << "Input note: " << report.inputNote << '\n';
    outputStream << "Failure note: " << report.failureNote << '\n';
}

} // namespace chapter05
