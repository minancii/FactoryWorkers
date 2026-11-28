#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <string>

// Invariant: Name, employee number, and hire date
// must not be empty or contain only whitespace.
class Employee
{
private:
    std::string name;
    std::string employeeNumber;
    std::string hireDate;

    static std::string checkedText(
        const std::string& value,
        const std::string& field);

public:
    Employee(const std::string& name,
        const std::string& employeeNumber,
        const std::string& hireDate);

    // Accessors
    std::string getName() const;
    std::string getEmployeeNumber() const;
    std::string getHireDate() const;

    // Mutators
    void setName(const std::string& name);
    void setEmployeeNumber(const std::string& number);
    void setHireDate(const std::string& date);

    void print(bool showRole = true) const;
};

#endif