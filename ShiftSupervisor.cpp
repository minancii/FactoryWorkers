#include "ShiftSupervisor.h"
#include "Validation.h"
#include <iostream>
#include <iomanip>

// Initialize Employee and supervisor fields.
ShiftSupervisor::ShiftSupervisor(
    const std::string& name,
    const std::string& employeeNumber,
    const std::string& hireDate,
    double annualSalary,
    double annualBonus)
    : Employee(name, employeeNumber, hireDate),
    annualSalary(Validation::checkedNonnegative(
        annualSalary, "Annual salary")),
    annualBonus(Validation::checkedNonnegative(
        annualBonus, "Annual production bonus"))
{
}

// Accessors
double ShiftSupervisor::getAnnualSalary() const
{
    return annualSalary;
}

double ShiftSupervisor::getAnnualBonus() const
{
    return annualBonus;
}

// Mutators
void ShiftSupervisor::setAnnualSalary(double salary)
{
    annualSalary = Validation::checkedNonnegative(
        salary, "Annual salary");
}

void ShiftSupervisor::setAnnualBonus(double bonus)
{
    annualBonus = Validation::checkedNonnegative(
        bonus, "Annual production bonus");
}

// Display base fields before supervisor fields.
void ShiftSupervisor::print(bool showRole) const
{
    Employee::print(false);

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Annual salary: $"
        << annualSalary << '\n';

    std::cout << "Annual production bonus: $"
        << annualBonus << '\n';

    if (showRole)
    {
        std::cout << "Role: Shift Supervisor\n";
    }
}