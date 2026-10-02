#pragma once

#include <iosfwd>
#include <string>

namespace chapter01 {

struct CompilerEnvironmentReport
{
    long long standardMacro;
    std::string standardInterpretation;
    std::string compilerFamily;
    std::string compileTimeBoundary;
};

CompilerEnvironmentReport captureCompilerEnvironmentReport();

void writeCompilerEnvironmentReport(
    std::ostream& outputStream,
    const CompilerEnvironmentReport& environmentReport
);

} // namespace chapter01
