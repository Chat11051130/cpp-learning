#ifndef CHAPTER02_OBJECT_REPORT_HPP
#define CHAPTER02_OBJECT_REPORT_HPP

#include <cstddef>
#include <string>

namespace chapter02 {

struct ObjectReport {
    int initialScore;
    int adjustedScore;
    int maximumScore;
    double temperatureCelsius;
    double temperatureFahrenheit;
    int itemCount;
    double distanceTotal;
    double averageDistance;
    int convertedDistance;
    bool scoreIsInExpectedRange;
    std::size_t integerSize;
    std::size_t doubleSize;
    std::string scopeNote;
    std::string automaticLifetimeNote;
};

int addBonusPoints(int currentScore, int bonusPoints);
ObjectReport buildObjectReport();
void printObjectReport(const ObjectReport& objectReport);

} // namespace chapter02

#endif // CHAPTER02_OBJECT_REPORT_HPP
