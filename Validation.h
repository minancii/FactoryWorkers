#ifndef VALIDATION_H
#define VALIDATION_H

#include <cmath>
#include <stdexcept>
#include <string>

namespace Validation
{
    // Check that a number is finite and nonnegative.
    inline double checkedNonnegative(
        double value, const std::string& field)
    {
        if (!std::isfinite(value) || value < 0.0)
        {
            throw std::invalid_argument(
                field + " must be finite and nonnegative.");
        }

        return value;
    }
}

#endif