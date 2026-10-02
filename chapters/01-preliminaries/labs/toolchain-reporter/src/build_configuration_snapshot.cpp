#include "chapter01/build_configuration_snapshot.hpp"

#include <ostream>
#include <string>

#ifndef CHAPTER01_BUILD_CONFIGURATION
#define CHAPTER01_BUILD_CONFIGURATION "Unknown"
#endif

namespace chapter01 {
namespace {

std::string readConfigurationName()
{
    const std::string cmakeConfigurationName = CHAPTER01_BUILD_CONFIGURATION;

    if (cmakeConfigurationName.empty()) {
        return "Unknown";
    }

    return cmakeConfigurationName;
}

std::string classifyConfiguration()
{
#if defined(CHAPTER01_DEBUG_CONFIGURATION)
    return "Debug-like";
#elif defined(CHAPTER01_RELEASE_CONFIGURATION)
    return "Release-like";
#else
    return "Custom or unspecified";
#endif
}

} // namespace

BuildConfigurationSnapshot captureBuildConfigurationSnapshot()
{
    return BuildConfigurationSnapshot{
        readConfigurationName(),
        classifyConfiguration(),
        "This snapshot comes from CMake target_compile_definitions at compile time."
    };
}

void writeBuildConfigurationSnapshot(
    std::ostream& outputStream,
    const BuildConfigurationSnapshot& configurationSnapshot
)
{
    outputStream << "Build configuration snapshot\n";
    outputStream << "CMake configuration: " << configurationSnapshot.configurationName << '\n';
    outputStream << "Configuration category: " << configurationSnapshot.configurationCategory << '\n';
    outputStream << "Boundary: " << configurationSnapshot.configurationBoundary << '\n';
}

} // namespace chapter01
