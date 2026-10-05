#ifndef CHAPTER05_CONTROL_FLOW_REPORT_HPP
#define CHAPTER05_CONTROL_FLOW_REPORT_HPP

#include <iosfwd>
#include <string>

namespace chapter05 {

struct ControlFlowReport {
    int inputScore;
    int inputAttempts;
    char inputGradeCode;
    bool inputSucceeded;
    bool failureDetected;
    std::string ifClassification;
    std::string switchClassification;
    int whileIterations;
    int doWhileIterations;
    int forSum;
    int continueSkippedCount;
    int breakStoppedAt;
    std::string outputNote;
    std::string inputNote;
    std::string failureNote;
};

ControlFlowReport buildControlFlowReport(std::istream& inputStream);
void printControlFlowReport(std::ostream& outputStream, const ControlFlowReport& report);

} // namespace chapter05

#endif // CHAPTER05_CONTROL_FLOW_REPORT_HPP
