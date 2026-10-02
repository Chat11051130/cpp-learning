#include "chapter01/compiler_environment_report.hpp"

#include <ostream>
#include <string>

namespace chapter01 {
namespace {

long long readStandardMacro()
{
    return __cplusplus;
}

std::string interpretStandardMacro(const long long standardMacro)
{
    if (standardMacro >= 202302L) {
        return "C++23 or later language mode is reported by __cplusplus.";
    }

    if (standardMacro >= 202002L) {
        return "C++20 language mode is reported by __cplusplus.";
    }

    if (standardMacro >= 201703L) {
        return "C++17 language mode is reported by __cplusplus.";
    }

    return "The reported language mode is earlier than C++17.";
}

std::string detectCompilerFamily()
{
#if defined(_MSC_VER)
    return "MSVC family compiler detected through _MSC_VER.";
#elif defined(__clang__)
    return "Clang family compiler detected through __clang__.";
#elif defined(__GNUC__)
    return "GCC family compiler detected through __GNUC__.";
#else
    return "Compiler family was not detected through the checked predefined macros.";
#endif
}

} // namespace

CompilerEnvironmentReport captureCompilerEnvironmentReport()
{
    const long long detectedStandardMacro = readStandardMacro();

    return CompilerEnvironmentReport{
        detectedStandardMacro,
        interpretStandardMacro(detectedStandardMacro),
        detectCompilerFamily(),
        "This report is compiled from predefined macros and target compile options."
    };
}

void writeCompilerEnvironmentReport(
    std::ostream& outputStream,
    const CompilerEnvironmentReport& environmentReport
)
{
    outputStream << "Compiler environment report\n";
    outputStream << "__cplusplus: " << environmentReport.standardMacro << '\n';
    outputStream << "Standard interpretation: " << environmentReport.standardInterpretation << '\n';
    outputStream << "Compiler family: " << environmentReport.compilerFamily << '\n';
    outputStream << "Boundary: " << environmentReport.compileTimeBoundary << '\n';
}

} // namespace chapter01
