#include "chapter02/object_report.hpp"

#include <iostream>
#include <string>

namespace chapter02 {

namespace {

double convertCelsiusToFahrenheit(double temperatureCelsius)
{
    return (temperatureCelsius * 9.0 / 5.0) + 32.0;
}

} // namespace

int addBonusPoints(int currentScore, int bonusPoints)
{
    return currentScore + bonusPoints;
}

ObjectReport buildObjectReport()
{
    int initialScore = 80;
    int bonusPoints(7);
    const int maximumScore{100};

    int adjustedScore;
    adjustedScore = addBonusPoints(initialScore, bonusPoints);

    double temperatureCelsius{37.0};
    double temperatureFahrenheit = convertCelsiusToFahrenheit(temperatureCelsius);

    int itemCount{4};
    double distanceTotal = 42.0;
    double averageDistance{distanceTotal / itemCount};
    int convertedDistance = static_cast<int>(averageDistance);

    bool scoreIsInExpectedRange = adjustedScore <= maximumScore;

    std::string scopeNote;
    {
        const int blockScopedCounter{1};
        scopeNote = "blockScopedCounter value while alive: " + std::to_string(blockScopedCounter);
    }

    const std::string automaticLifetimeNote{
        "local automatic objects in buildObjectReport end when the function returns"
    };

    return ObjectReport{
        initialScore,
        adjustedScore,
        maximumScore,
        temperatureCelsius,
        temperatureFahrenheit,
        itemCount,
        distanceTotal,
        averageDistance,
        convertedDistance,
        scoreIsInExpectedRange,
        sizeof(initialScore),
        sizeof(temperatureCelsius),
        scopeNote,
        automaticLifetimeNote
    };
}

void printObjectReport(const ObjectReport& objectReport)
{
    std::cout << std::boolalpha;
    std::cout << "Chapter 2 object/type report\n";
    std::cout << "initial score: " << objectReport.initialScore << '\n';
    std::cout << "adjusted score after assignment: " << objectReport.adjustedScore << '\n';
    std::cout << "maximum score: " << objectReport.maximumScore << '\n';
    std::cout << "temperature celsius: " << objectReport.temperatureCelsius << '\n';
    std::cout << "temperature fahrenheit: " << objectReport.temperatureFahrenheit << '\n';
    std::cout << "item count: " << objectReport.itemCount << '\n';
    std::cout << "distance total: " << objectReport.distanceTotal << '\n';
    std::cout << "average distance: " << objectReport.averageDistance << '\n';
    std::cout << "converted distance: " << objectReport.convertedDistance << '\n';
    std::cout << "score is in expected range: " << objectReport.scoreIsInExpectedRange << '\n';
    std::cout << "sizeof int object: " << objectReport.integerSize << '\n';
    std::cout << "sizeof double object: " << objectReport.doubleSize << '\n';
    std::cout << "scope note: " << objectReport.scopeNote << '\n';
    std::cout << "automatic lifetime note: " << objectReport.automaticLifetimeNote << '\n';
}

} // namespace chapter02
