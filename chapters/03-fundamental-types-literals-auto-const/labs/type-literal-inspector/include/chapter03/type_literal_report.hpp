#ifndef CHAPTER03_TYPE_LITERAL_REPORT_HPP
#define CHAPTER03_TYPE_LITERAL_REPORT_HPP

#include <cstddef>
#include <string>

namespace chapter03 {

struct TypeLiteralReport {
    int signedCount;
    long long largeCount;
    unsigned int capacityExample;
    double temperatureReading;
    bool truthValue;
    char gradeLetter;
    int autoDeducedIntegerValue;
    double autoDeducedFloatingValue;
    int maximumRetryCount;
    int intentionalConvertedValue;
    int integerDivisionResult;
    double preciseDivisionResult;
    std::size_t intSize;
    std::size_t longLongSize;
    std::size_t doubleSize;
    int intMin;
    int intMax;
    long long longLongMax;
    double doubleLowest;
    double doubleMax;
    std::string stringLiteralObservation;
};

TypeLiteralReport buildTypeLiteralReport();
void printTypeLiteralReport(const TypeLiteralReport& report);

} // namespace chapter03

#endif // CHAPTER03_TYPE_LITERAL_REPORT_HPP
