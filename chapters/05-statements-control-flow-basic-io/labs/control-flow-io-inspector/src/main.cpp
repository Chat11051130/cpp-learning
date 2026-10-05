#include "chapter05/control_flow_report.hpp"

#include <iostream>
#include <sstream>

int main()
{
    std::istringstream sampleInput{"82 3 B"};
    const chapter05::ControlFlowReport report{chapter05::buildControlFlowReport(sampleInput)};

    chapter05::printControlFlowReport(std::cout, report);

    return 0;
}
