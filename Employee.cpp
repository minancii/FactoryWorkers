#include "Employee.h"
#include <iostream>
#include <stdexcept>

// Reject empty and whitespace-only strings.
std::string Employee::checkedText(
    const std::string& value,
    const std::string& field)
{
    if (value.find_first_not_of(" \t\n\r\f\v")
        == std::string::npos)
    {
        throw std::invalid_argument(
            field + " cannot be blank.");
    }

    return value;
}

// Constructor
Employee::Employee(const std::string& name,
    const std::string& employeeNumber,
    const std::string& hireDate)
    : name(checkedText(name, "Name")),
    employeeNumber(checkedText(employeeNumber,
        "Employee number")),
    hireDate(checkedText(hireDate, "Hire date"))
{
}

// Accessors
std::string Employee::getName() const
{
    return name;
}

std::string Employee::getEmployeeNumber() const
{
    return employeeNumber;
}

std::string Employee::getHireDate() const
{
    return hireDate;
}

// Mutators
void Employee::setName(const std::string& name)
{
    this->name = checkedText(name, "Name");
}

void Employee::setEmployeeNumber(
    const std::string& number)
{
    employeeNumber = checkedText(number,
        "Employee number");
}

void Employee::setHireDate(const std::string& date)
{
    hireDate = checkedText(date, "Hire date");
}

// Display employee information.
void Employee::print(bool showRole) const
{
    std::cout << "Name: " << name << '\n';
    std::cout << "Employee number: "
        << employeeNumber << '\n';
    std::cout << "Hire date: " << hireDate << '\n';

    if (showRole)
    {
        std::cout << "Role: Employee\n";
    }
}