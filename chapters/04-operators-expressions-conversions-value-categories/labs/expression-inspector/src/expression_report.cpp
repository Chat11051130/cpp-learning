#include "chapter04/expression_report.hpp"

#include <iostream>
#include <string>

namespace chapter04 {

namespace {

bool recordTrue(int& count)
{
    ++count;
    return true;
}

bool recordFalse(int& count)
{
    ++count;
    return false;
}

} // namespace

ExpressionReport buildExpressionReport()
{
    constexpr int leftOperand{7};
    int rightOperand{2};
    int sumResult{leftOperand + rightOperand};
    int integerDivisionResult{leftOperand / rightOperand};
    double floatingDivisionResult{7.0 / 2.0};
    double mixedExpressionResult{leftOperand + 2.5};
    bool comparisonResult{leftOperand > rightOperand};

    int shortCircuitLeftCount{};
    int shortCircuitRightCount{};
    bool logicalAndResult{
        recordFalse(shortCircuitLeftCount) && recordTrue(shortCircuitRightCount)
    };
    bool logicalOrResult{
        recordTrue(shortCircuitLeftCount) || recordTrue(shortCircuitRightCount)
    };

    int assignedValue{};
    assignedValue = 10;

    int compoundAssignedValue{assignedValue};
    compoundAssignedValue += 5;

    int incrementValue{4};
    int prefixIncrementResult{++incrementValue};
    int postfixIncrementResult{incrementValue++};
    int valueAfterPostfixIncrement{incrementValue};

    double implicitConversionResult{leftOperand + 0.5};
    int explicitConversionResult{static_cast<int>(floatingDivisionResult)};

    return ExpressionReport{
        leftOperand,
        rightOperand,
        sumResult,
        integerDivisionResult,
        floatingDivisionResult,
        mixedExpressionResult,
        comparisonResult,
        logicalAndResult,
        logicalOrResult,
        shortCircuitLeftCount,
        shortCircuitRightCount,
        assignedValue,
        compoundAssignedValue,
        prefixIncrementResult,
        postfixIncrementResult,
        valueAfterPostfixIncrement,
        implicitConversionResult,
        explicitConversionResult,
        "named object can be assigned to",
        "arithmetic result cannot be assigned to"
    };
}

void printExpressionReport(const ExpressionReport& report)
{
    std::cout << std::boolalpha;
    std::cout << "Chapter 4 expression report\n";
    std::cout << "left operand: " << report.leftOperand << '\n';
    std::cout << "right operand: " << report.rightOperand << '\n';
    std::cout << "sum result: " << report.sumResult << '\n';
    std::cout << "integer division result: " << report.integerDivisionResult << '\n';
    std::cout << "floating division result: " << report.floatingDivisionResult << '\n';
    std::cout << "mixed expression result: " << report.mixedExpressionResult << '\n';
    std::cout << "comparison result: " << report.comparisonResult << '\n';
    std::cout << "logical and result: " << report.logicalAndResult << '\n';
    std::cout << "logical or result: " << report.logicalOrResult << '\n';
    std::cout << "short-circuit left count: " << report.shortCircuitLeftCount << '\n';
    std::cout << "short-circuit right count: " << report.shortCircuitRightCount << '\n';
    std::cout << "assigned value: " << report.assignedValue << '\n';
    std::cout << "compound assigned value: " << report.compoundAssignedValue << '\n';
    std::cout << "prefix increment result: " << report.prefixIncrementResult << '\n';
    std::cout << "postfix increment result: " << report.postfixIncrementResult << '\n';
    std::cout << "value after postfix increment: " << report.valueAfterPostfixIncrement << '\n';
    std::cout << "implicit conversion result: " << report.implicitConversionResult << '\n';
    std::cout << "explicit conversion result: " << report.explicitConversionResult << '\n';
    std::cout << "lvalue note: " << report.lvalueNote << '\n';
    std::cout << "prvalue note: " << report.prvalueNote << '\n';
}

} // namespace chapter04
