#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <limits>
#include <string>

#include "Employee.h"
#include "ProductionWorker.h"
#include "ShiftSupervisor.h"
#include "TeamLeader.h"

using namespace std;

int passed = 0;
int failed = 0;

// Report the result of a test.
void check(bool condition, const string& description)
{
    if (condition)
    {
        cout << "PASS: " << description << '\n';
        passed++;
    }
    else
    {
        cout << "FAIL: " << description << '\n';
        failed++;
    }
}

// Check that an invalid operation throws an exception.
template <typename Action>
void expectRejected(const string& description, Action action)
{
    try
    {
        action();
        check(false, description);
    }
    catch (const invalid_argument& e)
    {
        cout << "Rejected: " << e.what() << '\n';
        check(true, description);
    }
}

int main()
{
    cout << fixed << setprecision(2);
    cout << "=== Factory Workers Class Hierarchy ===\n";

    Employee employee(
        "Maya Chen", "E101", "2024-04-15");

    ProductionWorker worker(
        "Arun Patel", "E102", "2023-09-02",
        1, 22.50);

    ProductionWorker nightWorker(
        "Luis Rivera", "E103", "2022-08-10",
        2, 25.75);

    ShiftSupervisor supervisor(
        "Kai Brooks", "E104", "2020-01-05",
        61000.00, 3500.00);

    TeamLeader leader(
        "Nia Lewis", "E105", "2021-03-18",
        1, 28.00, 450.00, 20.0, 14.0);

    // T1: Employee construction and accessors
    cout << "\n=== T1: Employee Test ===\n";

    employee.print();

    check(employee.getName() == "Maya Chen" &&
        employee.getEmployeeNumber() == "E101" &&
        employee.getHireDate() == "2024-04-15",
        "Employee fields are correct.");

    // T2: ProductionWorker shifts
    cout << "\n=== T2: ProductionWorker Test ===\n";

    worker.print();

    cout << '\n';

    nightWorker.print();

    check(worker.getShift() == 1 &&
        worker.getHourlyRate() == 22.50 &&
        worker.getName() == "Arun Patel" &&
        worker.getEmployeeNumber() == "E102" &&
        worker.getHireDate() == "2023-09-02",
        "Day worker fields are correct.");

    check(nightWorker.getShift() == 2 &&
        nightWorker.getHourlyRate() == 25.75 &&
        nightWorker.getName() == "Luis Rivera" &&
        nightWorker.getEmployeeNumber() == "E103" &&
        nightWorker.getHireDate() == "2022-08-10",
        "Night worker fields are correct.");

    // T3: Supervisor and team leader
    cout << "\n=== T3: Supervisor and Team Leader ===\n";

    supervisor.print();

    cout << '\n';

    leader.print();

    check(supervisor.getAnnualSalary() == 61000.00 &&
        supervisor.getAnnualBonus() == 3500.00 &&
        supervisor.getName() == "Kai Brooks" &&
        supervisor.getEmployeeNumber() == "E104" &&
        supervisor.getHireDate() == "2020-01-05",
        "Supervisor fields are correct.");

    check(leader.getMonthlyBonus() == 450.00 &&
        leader.getRequiredHours() == 20.0 &&
        leader.getAttendedHours() == 14.0,
        "Team leader fields are correct.");

    // T4: Constructor chaining
    cout << "\n=== T4: Constructor Chaining ===\n";

    check(leader.getName() == "Nia Lewis" &&
        leader.getEmployeeNumber() == "E105" &&
        leader.getHireDate() == "2021-03-18" &&
        leader.getShift() == 1 &&
        leader.getHourlyRate() == 28.00 &&
        leader.getMonthlyBonus() == 450.00 &&
        leader.getRequiredHours() == 20.0 &&
        leader.getAttendedHours() == 14.0,
        "All TeamLeader constructor values are correct.");

    // T5: Function hiding
    cout << "\n=== T5: Function Hiding ===\n";

    cout << "\nworker.print():\n";
    worker.print();

    cout << "\nworker.Employee::print():\n";
    worker.Employee::print();

    cout << "\nleader.print():\n";
    leader.print();

    cout << "\nleader.ProductionWorker::print():\n";
    leader.ProductionWorker::print();

    // T6: Employee invariant
    cout << "\n=== T6: Employee Validation ===\n";

    expectRejected("Empty name rejected.", []()
        {
            Employee invalid("", "E200", "2024-01-01");
        });

    expectRejected("Blank employee number rejected.", []()
        {
            Employee invalid("Test Employee", "   ", "2024-01-01");
        });

    expectRejected("Blank hire date rejected.", []()
        {
            Employee invalid("Test Employee", "E200", "\t ");
        });

    expectRejected("Blank name setter rejected.", [&]()
        {
            employee.setName("   ");
        });

    expectRejected("Empty number setter rejected.", [&]()
        {
            employee.setEmployeeNumber("");
        });

    expectRejected("Blank date setter rejected.", [&]()
        {
            employee.setHireDate("   ");
        });

    check(employee.getName() == "Maya Chen" &&
        employee.getEmployeeNumber() == "E101" &&
        employee.getHireDate() == "2024-04-15",
        "Employee state retained after rejected updates.");

    // T7: ProductionWorker invariant
    cout << "\n=== T7: ProductionWorker Validation ===\n";

    expectRejected("Constructor rejects shift 0.", []()
        {
            ProductionWorker invalid(
                "Test", "E201", "2024-01-01", 0, 20.0);
        });

    expectRejected("Constructor rejects shift 3.", []()
        {
            ProductionWorker invalid(
                "Test", "E201", "2024-01-01", 3, 20.0);
        });

    expectRejected("Constructor rejects negative rate.", []()
        {
            ProductionWorker invalid(
                "Test", "E201", "2024-01-01", 1, -5.0);
        });

    expectRejected("Constructor rejects infinite rate.", []()
        {
            ProductionWorker invalid(
                "Test", "E201", "2024-01-01", 1,
                numeric_limits<double>::infinity());
        });

    expectRejected("Worker rejects inherited blank name.", []()
        {
            ProductionWorker invalid(
                "", "E201", "2024-01-01", 1, 20.0);
        });

    expectRejected("Setter rejects shift 0.", [&]()
        {
            worker.setShift(0);
        });

    expectRejected("Setter rejects shift 3.", [&]()
        {
            worker.setShift(3);
        });

    expectRejected("Setter rejects negative rate.", [&]()
        {
            worker.setHourlyRate(-10.0);
        });

    expectRejected("Setter rejects infinite rate.", [&]()
        {
            worker.setHourlyRate(
                numeric_limits<double>::infinity());
        });

    expectRejected("Setter rejects NaN rate.", [&]()
        {
            worker.setHourlyRate(
                numeric_limits<double>::quiet_NaN());
        });

    check(worker.getShift() == 1 &&
        worker.getHourlyRate() == 22.50,
        "Worker state retained after rejected updates.");

    // T8: ShiftSupervisor invariant
    cout << "\n=== T8: Supervisor Validation ===\n";

    expectRejected("Constructor rejects negative salary.", []()
        {
            ShiftSupervisor invalid(
                "Test", "E202", "2024-01-01",
                -100.0, 500.0);
        });

    expectRejected("Constructor rejects negative bonus.", []()
        {
            ShiftSupervisor invalid(
                "Test", "E202", "2024-01-01",
                50000.0, -100.0);
        });

    expectRejected("Supervisor rejects inherited blank ID.", []()
        {
            ShiftSupervisor invalid(
                "Test", "   ", "2024-01-01",
                50000.0, 500.0);
        });

    expectRejected("Setter rejects negative salary.", [&]()
        {
            supervisor.setAnnualSalary(-1000.0);
        });

    expectRejected("Setter rejects negative bonus.", [&]()
        {
            supervisor.setAnnualBonus(-500.0);
        });

    expectRejected("Setter rejects infinite salary.", [&]()
        {
            supervisor.setAnnualSalary(
                numeric_limits<double>::infinity());
        });

    expectRejected("Setter rejects NaN bonus.", [&]()
        {
            supervisor.setAnnualBonus(
                numeric_limits<double>::quiet_NaN());
        });

    check(supervisor.getAnnualSalary() == 61000.00 &&
        supervisor.getAnnualBonus() == 3500.00,
        "Supervisor state retained after rejected updates.");

    // T9: TeamLeader invariant
    cout << "\n=== T9: Team Leader Validation ===\n";

    expectRejected("Constructor rejects negative monthly bonus.", []()
        {
            TeamLeader invalid(
                "Test", "E203", "2024-01-01",
                1, 25.0, -100.0, 20.0, 10.0);
        });

    expectRejected("Constructor rejects negative required hours.", []()
        {
            TeamLeader invalid(
                "Test", "E203", "2024-01-01",
                1, 25.0, 400.0, -20.0, 10.0);
        });

    expectRejected("Constructor rejects negative attended hours.", []()
        {
            TeamLeader invalid(
                "Test", "E203", "2024-01-01",
                1, 25.0, 400.0, 20.0, -10.0);
        });

    expectRejected("Team leader rejects inherited invalid shift.", []()
        {
            TeamLeader invalid(
                "Test", "E203", "2024-01-01",
                3, 25.0, 400.0, 20.0, 10.0);
        });

    expectRejected("Team leader rejects inherited blank date.", []()
        {
            TeamLeader invalid(
                "Test", "E203", "",
                1, 25.0, 400.0, 20.0, 10.0);
        });

    expectRejected("Team leader rejects inherited negative rate.", []()
        {
            TeamLeader invalid(
                "Test", "E203", "2024-01-01",
                1, -25.0, 400.0, 20.0, 10.0);
        });

    expectRejected("Setter rejects negative monthly bonus.", [&]()
        {
            leader.setMonthlyBonus(-100.0);
        });

    expectRejected("Setter rejects negative required hours.", [&]()
        {
            leader.setRequiredHours(-10.0);
        });

    expectRejected("Setter rejects negative attended hours.", [&]()
        {
            leader.setAttendedHours(-5.0);
        });

    expectRejected("Setter rejects infinite training hours.", [&]()
        {
            leader.setRequiredHours(
                numeric_limits<double>::infinity());
        });

    expectRejected("Setter rejects NaN monthly bonus.", [&]()
        {
            leader.setMonthlyBonus(
                numeric_limits<double>::quiet_NaN());
        });

    check(leader.getMonthlyBonus() == 450.00 &&
        leader.getRequiredHours() == 20.0 &&
        leader.getAttendedHours() == 14.0,
        "Team leader state retained after rejected updates.");

    // T10: Valid boundary values
    cout << "\n=== T10: Boundary Tests ===\n";

    ProductionWorker zeroWorker(
        "Zero Worker", "E301", "2024-01-01",
        1, 0.0);

    ShiftSupervisor zeroSupervisor(
        "Zero Supervisor", "E302", "2024-01-01",
        0.0, 0.0);

    TeamLeader zeroLeader(
        "Zero Leader", "E303", "2024-01-01",
        2, 0.0, 0.0, 0.0, 0.0);

    check(zeroWorker.getHourlyRate() == 0.0,
        "Zero hourly rate accepted.");

    check(zeroSupervisor.getAnnualSalary() == 0.0 &&
        zeroSupervisor.getAnnualBonus() == 0.0,
        "Zero salary and annual bonus accepted.");

    check(zeroLeader.getHourlyRate() == 0.0 &&
        zeroLeader.getMonthlyBonus() == 0.0 &&
        zeroLeader.getRequiredHours() == 0.0 &&
        zeroLeader.getAttendedHours() == 0.0,
        "Zero pay, monthly bonus and training accepted.");

    zeroLeader.print();

    TeamLeader extraTraining(
        "Extra Training", "E304", "2024-01-01",
        1, 28.0, 450.0, 20.0, 25.0);

    check(extraTraining.getRequiredHours() == 20.0 &&
        extraTraining.getAttendedHours() == 25.0,
        "Attended hours may exceed required hours.");

    // Test zero values through setters as well.
    worker.setHourlyRate(0.0);
    supervisor.setAnnualSalary(0.0);
    supervisor.setAnnualBonus(0.0);
    leader.setMonthlyBonus(0.0);
    leader.setRequiredHours(0.0);
    leader.setAttendedHours(0.0);

    check(worker.getHourlyRate() == 0.0 &&
        supervisor.getAnnualSalary() == 0.0 &&
        supervisor.getAnnualBonus() == 0.0 &&
        leader.getMonthlyBonus() == 0.0 &&
        leader.getRequiredHours() == 0.0 &&
        leader.getAttendedHours() == 0.0,
        "Setters accept valid zero values.");

    // T11: Mutators and inherited invariants
    cout << "\n=== T11: Mutator Tests ===\n";

    employee.setName("Maya Smith");
    employee.setEmployeeNumber("E110");
    employee.setHireDate("2024-05-01");

    check(employee.getName() == "Maya Smith" &&
        employee.getEmployeeNumber() == "E110" &&
        employee.getHireDate() == "2024-05-01",
        "Employee updates successful.");

    worker.setShift(2);
    worker.setHourlyRate(24.00);

    check(worker.getShift() == 2 &&
        worker.getHourlyRate() == 24.00,
        "Worker updates successful.");

    supervisor.setAnnualSalary(63000.00);
    supervisor.setAnnualBonus(4000.00);

    check(supervisor.getAnnualSalary() == 63000.00 &&
        supervisor.getAnnualBonus() == 4000.00,
        "Supervisor updates successful.");

    leader.setName("Nia Williams");
    leader.setShift(2);
    leader.setHourlyRate(30.00);
    leader.setMonthlyBonus(500.00);
    leader.setRequiredHours(20.0);
    leader.setAttendedHours(25.0);

    check(leader.getName() == "Nia Williams" &&
        leader.getShift() == 2 &&
        leader.getHourlyRate() == 30.00 &&
        leader.getMonthlyBonus() == 500.00 &&
        leader.getRequiredHours() == 20.0 &&
        leader.getAttendedHours() == 25.0,
        "Team leader and inherited updates successful.");

    // Rejected updates must preserve the new values.
    expectRejected("Employee rejects blank updated name.", [&]()
        {
            employee.setName("");
        });

    expectRejected("Worker rejects invalid updated shift.", [&]()
        {
            worker.setShift(3);
        });

    expectRejected("Supervisor rejects invalid updated bonus.", [&]()
        {
            supervisor.setAnnualBonus(-1.0);
        });

    expectRejected("Team leader rejects invalid updated hours.", [&]()
        {
            leader.setAttendedHours(-1.0);
        });

    expectRejected("Team leader rejects inherited blank name.", [&]()
        {
            leader.setName("   ");
        });

    expectRejected("Team leader rejects inherited invalid shift.", [&]()
        {
            leader.setShift(0);
        });

    expectRejected("Team leader rejects inherited negative rate.", [&]()
        {
            leader.setHourlyRate(-1.0);
        });

    expectRejected("Worker rejects inherited blank date.", [&]()
        {
            worker.setHireDate("");
        });

    expectRejected("Supervisor rejects inherited blank ID.", [&]()
        {
            supervisor.setEmployeeNumber(" ");
        });

    check(employee.getName() == "Maya Smith" &&
        employee.getEmployeeNumber() == "E110" &&
        employee.getHireDate() == "2024-05-01" &&
        worker.getName() == "Arun Patel" &&
        worker.getHireDate() == "2023-09-02" &&
        worker.getShift() == 2 &&
        worker.getHourlyRate() == 24.00 &&
        supervisor.getEmployeeNumber() == "E104" &&
        supervisor.getAnnualSalary() == 63000.00 &&
        supervisor.getAnnualBonus() == 4000.00 &&
        leader.getName() == "Nia Williams" &&
        leader.getEmployeeNumber() == "E105" &&
        leader.getHireDate() == "2021-03-18" &&
        leader.getShift() == 2 &&
        leader.getHourlyRate() == 30.00 &&
        leader.getMonthlyBonus() == 500.00 &&
        leader.getRequiredHours() == 20.0 &&
        leader.getAttendedHours() == 25.0,
        "Valid values retained after invalid updates.");

    // Final display of all updated objects.
    cout << "\n=== Final Employee Displays ===\n";

    employee.print();
    cout << '\n';

    worker.print();
    cout << '\n';

    nightWorker.print();
    cout << '\n';

    supervisor.print();
    cout << '\n';

    leader.print();

    // Final test summary
    cout << "\n=== Test Summary ===\n";
    cout << "Checks passed: " << passed << '\n';
    cout << "Checks failed: " << failed << '\n';

    if (failed == 0)
        cout << "ALL AUTOMATED CHECKS PASSED.\n";
    else
        cout << "SOME CHECKS FAILED.\n";

    return failed == 0 ? 0 : 1;
}