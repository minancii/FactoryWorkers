#include <iostream>
#include <stdexcept>
#include "TeamLeader.h"
#include "ShiftSupervisor.h"
#include "Employee.h"
#include "ProductionWorker.h"

using namespace std;

int main()
{
    cout << "=== Factory Workers ===\n\n";

    // Employee test
    cout << "--- Employee Test ---\n";

    Employee employee("Maya Chen", "E101",
        "2024-04-15");

    employee.print();

    cout << "\n--- Employee Update Test ---\n";

    employee.setName("Maya Smith");

    cout << "Updated name: "
        << employee.getName() << '\n';

    cout << "\n--- Invalid Employee Test ---\n";

    try
    {
        employee.setName("   ");
        cout << "FAIL: Blank name was accepted.\n";
    }
    catch (const invalid_argument& e)
    {
        cout << "Rejected: " << e.what() << '\n';

        cout << "Name after rejected update: "
            << employee.getName() << '\n';

        if (employee.getName() == "Maya Smith")
            cout << "PASS: Previous value retained.\n";
        else
            cout << "FAIL: Previous value changed.\n";
    }

    // Day shift worker
    cout << "\n--- Day Shift Worker ---\n";

    ProductionWorker worker("Arun Patel", "E102",
        "2023-09-02", 1, 22.50);

    worker.print();

    // Night shift worker
    cout << "\n--- Night Shift Worker ---\n";

    ProductionWorker nightWorker("Luis Rivera", "E103",
        "2022-08-10", 2, 25.75);

    nightWorker.print();

    // Valid worker updates
    cout << "\n--- Worker Update Test ---\n";

    worker.setShift(2);
    worker.setHourlyRate(24.00);

    cout << "Updated shift: "
        << worker.getShift() << '\n';

    cout << "Updated hourly rate: $"
        << worker.getHourlyRate() << '\n';

    // Invalid shift test
    cout << "\n--- Invalid Shift Test ---\n";

    try
    {
        worker.setShift(3);
        cout << "FAIL: Invalid shift accepted.\n";
    }
    catch (const invalid_argument& e)
    {
        cout << "Rejected: " << e.what() << '\n';

        if (worker.getShift() == 2)
            cout << "PASS: Previous shift retained.\n";
        else
            cout << "FAIL: Previous shift changed.\n";
    }

    // Boundary test
    cout << "\n--- Zero Hourly Rate Test ---\n";

    worker.setHourlyRate(0.0);

    if (worker.getHourlyRate() == 0.0)
        cout << "PASS: Zero hourly rate accepted.\n";
    else
        cout << "FAIL: Incorrect hourly rate.\n";
    // Shift supervisor test
    cout << "\n--- Shift Supervisor Test ---\n";

    ShiftSupervisor supervisor(
        "Kai Brooks", "E104", "2020-01-05",
        61000.00, 3500.00);

    supervisor.print();

    // Valid supervisor updates
    cout << "\n--- Supervisor Update Test ---\n";

    supervisor.setAnnualSalary(63000.00);
    supervisor.setAnnualBonus(4000.00);

    cout << "Updated annual salary: $"
        << supervisor.getAnnualSalary() << '\n';

    cout << "Updated annual bonus: $"
        << supervisor.getAnnualBonus() << '\n';

    // Invalid bonus test
    cout << "\n--- Invalid Supervisor Bonus Test ---\n";

    try
    {
        supervisor.setAnnualBonus(-500.00);
        cout << "FAIL: Negative bonus accepted.\n";
    }
    catch (const invalid_argument& e)
    {
        cout << "Rejected: " << e.what() << '\n';

        cout << "Bonus after rejected update: $"
            << supervisor.getAnnualBonus() << '\n';

        if (supervisor.getAnnualBonus() == 4000.00)
            cout << "PASS: Previous bonus retained.\n";
        else
            cout << "FAIL: Previous bonus changed.\n";
    }

    // Zero bonus boundary test
    cout << "\n--- Zero Bonus Test ---\n";

    supervisor.setAnnualBonus(0.0);

    if (supervisor.getAnnualBonus() == 0.0)
        cout << "PASS: Zero bonus accepted.\n";
    else
        cout << "FAIL: Incorrect bonus value.\n";
    // Team leader test
    cout << "\n--- Team Leader Test ---\n";

    TeamLeader leader(
        "Nia Lewis", "E105", "2021-03-18",
        1, 28.00, 450.00, 20.0, 14.0);

    leader.print();

    // Valid team leader updates
    cout << "\n--- Team Leader Update Test ---\n";

    leader.setMonthlyBonus(500.00);
    leader.setRequiredHours(25.0);
    leader.setAttendedHours(18.0);

    cout << "Updated monthly bonus: $"
        << leader.getMonthlyBonus() << '\n';

    cout << "Updated required hours: "
        << leader.getRequiredHours() << '\n';

    cout << "Updated attended hours: "
        << leader.getAttendedHours() << '\n';

    // Invalid training hours test
    cout << "\n--- Invalid Training Hours Test ---\n";

    try
    {
        leader.setAttendedHours(-5.0);
        cout << "FAIL: Negative hours accepted.\n";
    }
    catch (const invalid_argument& e)
    {
        cout << "Rejected: " << e.what() << '\n';

        cout << "Hours after rejected update: "
            << leader.getAttendedHours() << '\n';

        if (leader.getAttendedHours() == 18.0)
            cout << "PASS: Previous hours retained.\n";
        else
            cout << "FAIL: Previous hours changed.\n";
    }

    // Boundary test
    cout << "\n--- Zero Training Hours Test ---\n";

    leader.setRequiredHours(0.0);
    leader.setAttendedHours(0.0);

    if (leader.getRequiredHours() == 0.0 &&
        leader.getAttendedHours() == 0.0)
        cout << "PASS: Zero training hours accepted.\n";
    else
        cout << "FAIL: Incorrect training hours.\n";

    // Attended hours may exceed required hours.
    cout << "\n--- Extra Training Hours Test ---\n";

    leader.setRequiredHours(20.0);
    leader.setAttendedHours(25.0);

    if (leader.getAttendedHours() >
        leader.getRequiredHours())
        cout << "PASS: Extra training hours accepted.\n";
    else
        cout << "FAIL: Extra training hours not retained.\n";
    return 0;
}