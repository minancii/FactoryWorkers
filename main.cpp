#include <iostream>
#include <stdexcept>
#include "Employee.h"

using namespace std;

int main()
{
    cout << "=== Factory Workers ===\n\n";

    // Test a valid Employee object.
    cout << "--- Employee Test ---\n";

    Employee employee("Maya Chen", "E101",
        "2024-04-15");

    employee.print();

    // Test a valid setter and getter.
    cout << "\n--- Employee Update Test ---\n";

    employee.setName("Maya Smith");

    cout << "Updated name: "
        << employee.getName() << '\n';

    // Test an invalid setter.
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
        {
            cout << "PASS: Previous value retained.\n";
        }
        else
        {
            cout << "FAIL: Previous value changed.\n";
        }
    }

    return 0;
}