#ifndef TEAMLEADER_H
#define TEAMLEADER_H

#include "ProductionWorker.h"

// Invariant: Employee and ProductionWorker invariants
// must hold. Monthly bonus, required training hours,
// and attended training hours must be finite and
// nonnegative. Attended hours may exceed required hours.
class TeamLeader : public ProductionWorker
{
private:
    double monthlyBonus;
    double requiredHours;
    double attendedHours;

public:
    TeamLeader(const std::string& name,
        const std::string& employeeNumber,
        const std::string& hireDate,
        int shift,
        double hourlyRate,
        double monthlyBonus,
        double requiredHours,
        double attendedHours);

    // Accessors
    double getMonthlyBonus() const;
    double getRequiredHours() const;
    double getAttendedHours() const;

    // Mutators
    void setMonthlyBonus(double bonus);
    void setRequiredHours(double hours);
    void setAttendedHours(double hours);

    void print(bool showRole = true) const;
};

#endif