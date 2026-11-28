#include "ProductionWorker.h"
#include "Validation.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

// Only day and night shifts are allowed.
int ProductionWorker::checkedShift(int value)
{
    if (value != 1 && value != 2)
    {
        throw std::invalid_argument(
            "Shift must be 1 or 2.");
    }

    return value;
}

// Initialize the base class and worker fields.
ProductionWorker::ProductionWorker(
    const std::string& name,
    const std::string& employeeNumber,
    const std::string& hireDate,
    int shift,
    double hourlyRate)
    : Employee(name, employeeNumber, hireDate),
    shift(checkedShift(shift)),
    hourlyRate(Validation::checkedNonnegative(
        hourlyRate, "Hourly rate"))
{
}

// Accessors
int ProductionWorker::getShift() const
{
    return shift;
}

double ProductionWorker::getHourlyRate() const
{
    return hourlyRate;
}

// Mutators
void ProductionWorker::setShift(int shift)
{
    this->shift = checkedShift(shift);
}

void ProductionWorker::setHourlyRate(double rate)
{
    hourlyRate = Validation::checkedNonnegative(
        rate, "Hourly rate");
}

// Display inherited information before worker fields.
void ProductionWorker::print(bool showRole) const
{
    Employee::print(false);

    std::cout << "Shift: " << shift;

    if (shift == 1)
        std::cout << " (Day)\n";
    else
        std::cout << " (Night)\n";

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Hourly rate: $"
        << hourlyRate << '\n';

    if (showRole)
    {
        std::cout << "Role: Production Worker\n";
    }
}