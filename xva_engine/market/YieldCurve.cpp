#include "YieldCurve.h"
#include <cmath>
#include <stdexcept>

YieldCurve::YieldCurve(const std::vector<double>& times,
    const std::vector<double>& rates)
    : times_(times), rates_(rates)
{
    if (times_.empty() || rates_.empty())
    {
        throw std::invalid_argument("Times and rates must not be empty.");
    }

    if (times_.size() != rates_.size())
    {
        throw std::invalid_argument("Times and rates must have the same size.");
    }
}

double YieldCurve::discount(double t) const
{
    if (t < 0.0)
    {
        throw std::invalid_argument("Time must be non-negative.");
    }

    if (t == 0.0)
    {
        return 1.0;
    }

    double r = rates_.back();

    for (size_t i = 0; i < times_.size(); ++i)
    {
        if (t <= times_[i])
        {
            r = rates_[i];
            break;
        }
    }

    return std::exp(-r * t);
}