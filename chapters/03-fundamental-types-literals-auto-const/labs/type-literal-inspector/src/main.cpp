#include "chapter03/type_literal_report.hpp"

int main()
{
    const chapter03::TypeLiteralReport report = chapter03::buildTypeLiteralReport();
    chapter03::printTypeLiteralReport(report);

    return 0;
}
