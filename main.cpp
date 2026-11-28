#include <iostream>
#include <stdexcept>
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

    return 0;
}