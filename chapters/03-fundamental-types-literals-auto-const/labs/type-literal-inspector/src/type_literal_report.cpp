#include "chapter03/type_literal_report.hpp"

#include <iostream>
#include <limits>
#include <string>

namespace chapter03 {

TypeLiteralReport buildTypeLiteralReport()
{
    int signedCount{42};
    long long largeCount{9'000'000'000LL};
    unsigned int capacityExample{120U};
    double temperatureReading{36.6};
    bool truthValue{signedCount < largeCount};
    char gradeLetter{'A'};

    auto autoDeducedIntegerValue = 17;
    auto autoDeducedFloatingValue = 17.5;
    const int maximumRetryCount{3};

    int intentionalConvertedValue{static_cast<int>(temperatureReading)};
    int integerDivisionResult{7 / 2};
    double preciseDivisionResult{7.0 / 2.0};
    std::string stringLiteralObservation{"fundamental types"};

    return TypeLiteralReport{
        signedCount,
        largeCount,
        capacityExample,
        temperatureReading,
        truthValue,
        gradeLetter,
        autoDeducedIntegerValue,
        autoDeducedFloatingValue,
        maximumRetryCount,
        intentionalConvertedValue,
        integerDivisionResult,
        preciseDivisionResult,
        sizeof(int),
        sizeof(long long),
        sizeof(double),
        std::numeric_limits<int>::min(),
        std::numeric_limits<int>::max(),
        std::numeric_limits<long long>::max(),
        std::numeric_limits<double>::lowest(),
        std::numeric_limits<double>::max(),
        stringLiteralObservation
    };
}

void printTypeLiteralReport(const TypeLiteralReport& report)
{
    std::cout << std::boolalpha;
    std::cout << "Chapter 3 type/literal report\n";
    std::cout << "signed count: " << report.signedCount << '\n';
    std::cout << "large count: " << report.largeCount << '\n';
    std::cout << "unsigned capacity example: " << report.capacityExample << '\n';
    std::cout << "temperature reading: " << report.temperatureReading << '\n';
    std::cout << "truth value: " << report.truthValue << '\n';
    std::cout << "grade letter: " << report.gradeLetter << '\n';
    std::cout << "auto deduced integer value: " << report.autoDeducedIntegerValue << '\n';
    std::cout << "auto deduced floating value: " << report.autoDeducedFloatingValue << '\n';
    std::cout << "const maximum retry count: " << report.maximumRetryCount << '\n';
    std::cout << "intentional converted value: " << report.intentionalConvertedValue << '\n';
    std::cout << "integer division result: " << report.integerDivisionResult << '\n';
    std::cout << "precise division result: " << report.preciseDivisionResult << '\n';
    std::cout << "string literal observation: " << report.stringLiteralObservation << '\n';
    std::cout << "sizeof int: " << report.intSize << '\n';
    std::cout << "sizeof long long: " << report.longLongSize << '\n';
    std::cout << "sizeof double: " << report.doubleSize << '\n';
    std::cout << "int min: " << report.intMin << '\n';
    std::cout << "int max: " << report.intMax << '\n';
    std::cout << "long long max: " << report.longLongMax << '\n';
    std::cout << "double lowest: " << report.doubleLowest << '\n';
    std::cout << "double max: " << report.doubleMax << '\n';
}

} // namespace chapter03
