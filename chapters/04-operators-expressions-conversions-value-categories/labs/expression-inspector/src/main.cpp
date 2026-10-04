#include "chapter04/expression_report.hpp"

int main()
{
    const chapter04::ExpressionReport report = chapter04::buildExpressionReport();
    chapter04::printExpressionReport(report);

    return 0;
}
