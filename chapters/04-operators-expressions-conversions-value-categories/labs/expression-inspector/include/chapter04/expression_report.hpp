#ifndef CHAPTER04_EXPRESSION_REPORT_HPP
#define CHAPTER04_EXPRESSION_REPORT_HPP

#include <string>

namespace chapter04 {

struct ExpressionReport {
    int leftOperand;
    int rightOperand;
    int sumResult;
    int integerDivisionResult;
    double floatingDivisionResult;
    double mixedExpressionResult;
    bool comparisonResult;
    bool logicalAndResult;
    bool logicalOrResult;
    int shortCircuitLeftCount;
    int shortCircuitRightCount;
    int assignedValue;
    int compoundAssignedValue;
    int prefixIncrementResult;
    int postfixIncrementResult;
    int valueAfterPostfixIncrement;
    double implicitConversionResult;
    int explicitConversionResult;
    std::string lvalueNote;
    std::string prvalueNote;
};

ExpressionReport buildExpressionReport();
void printExpressionReport(const ExpressionReport& report);

} // namespace chapter04

#endif // CHAPTER04_EXPRESSION_REPORT_HPP
