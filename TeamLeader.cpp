#include "TeamLeader.h"
#include "Validation.h"
#include <iostream>
#include <iomanip>

// Initialize the direct base class and leader fields.
TeamLeader::TeamLeader(
    const std::string& name,
    const std::string& employeeNumber,
    const std::string& hireDate,
    int shift,
    double hourlyRate,
    double monthlyBonus,
    double requiredHours,
    double attendedHours)
    : ProductionWorker(name, employeeNumber,
        hireDate, shift, hourlyRate),
    monthlyBonus(Validation::checkedNonnegative(
        monthlyBonus, "Monthly bonus")),
    requiredHours(Validation::checkedNonnegative(
        requiredHours, "Required training hours")),
    attendedHours(Validation::checkedNonnegative(
        attendedHours, "Attended training hours"))
{
}

// Accessors
double TeamLeader::getMonthlyBonus() const
{
    return monthlyBonus;
}

double TeamLeader::getRequiredHours() const
{
    return requiredHours;
}

double TeamLeader::getAttendedHours() const
{
    return attendedHours;
}

// Mutators
void TeamLeader::setMonthlyBonus(double bonus)
{
    monthlyBonus = Validation::checkedNonnegative(
        bonus, "Monthly bonus");
}

void TeamLeader::setRequiredHours(double hours)
{
    requiredHours = Validation::checkedNonnegative(
        hours, "Required training hours");
}

void TeamLeader::setAttendedHours(double hours)
{
    attendedHours = Validation::checkedNonnegative(
        hours, "Attended training hours");
}

// Display inherited fields before team leader fields.
void TeamLeader::print(bool showRole) const
{
    ProductionWorker::print(false);

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Monthly bonus: $"
        << monthlyBonus << '\n';

    std::cout << "Required training hours: "
        << requiredHours << '\n';

    std::cout << "Attended training hours: "
        << attendedHours << '\n';

    if (showRole)
    {
        std::cout << "Role: Team Leader\n";
    }
}