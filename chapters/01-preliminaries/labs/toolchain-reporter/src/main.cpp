#include "chapter01/build_configuration_snapshot.hpp"
#include "chapter01/compiler_environment_report.hpp"

#include <iostream>

int main()
{
    const chapter01::CompilerEnvironmentReport environmentReport =
        chapter01::captureCompilerEnvironmentReport();
    const chapter01::BuildConfigurationSnapshot configurationSnapshot =
        chapter01::captureBuildConfigurationSnapshot();

    chapter01::writeCompilerEnvironmentReport(std::cout, environmentReport);
    std::cout << '\n';
    chapter01::writeBuildConfigurationSnapshot(std::cout, configurationSnapshot);

    return 0;
}
