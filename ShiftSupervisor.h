#ifndef SHIFTSUPERVISOR_H
#define SHIFTSUPERVISOR_H

#include "Employee.h"

// Invariant: Employee invariants must hold.
// Annual salary and annual production bonus
// must be finite and nonnegative.
class ShiftSupervisor : public Employee
{
private:
    double annualSalary;
    double annualBonus;

public:
    ShiftSupervisor(const std::string& name,
        const std::string& employeeNumber,
        const std::string& hireDate,
        double annualSalary,
        double annualBonus);

    // Accessors
    double getAnnualSalary() const;
    double getAnnualBonus() const;

    // Mutators
    void setAnnualSalary(double salary);
    void setAnnualBonus(double bonus);

    void print(bool showRole = true) const;
};

#endif