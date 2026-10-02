#include "chapter02/object_report.hpp"

int main()
{
    const chapter02::ObjectReport objectReport = chapter02::buildObjectReport();
    chapter02::printObjectReport(objectReport);

    return 0;
}
