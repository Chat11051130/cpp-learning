#pragma once

#include <iosfwd>
#include <string>

namespace chapter01 {

struct BuildConfigurationSnapshot
{
    std::string configurationName;
    std::string configurationCategory;
    std::string configurationBoundary;
};

BuildConfigurationSnapshot captureBuildConfigurationSnapshot();

void writeBuildConfigurationSnapshot(
    std::ostream& outputStream,
    const BuildConfigurationSnapshot& configurationSnapshot
);

} // namespace chapter01
