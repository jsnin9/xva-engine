#include "CreditCurve.h"
#include <cmath>
#include <stdexcept>

CreditCurve::CreditCurve(double hazardRate)
    : hazardRate_(hazardRate)
{
    if (hazardRate_ < 0.0)
    {
        throw std::invalid_argument("Hazard rate must be non-negative.");
    }
}

double CreditCurve::survivalProbability(double t) const
{
    if (t < 0.0)
    {
        throw std::invalid_argument("Time must be non-negative.");
    }

    return std::exp(-hazardRate_ * t);
}

double CreditCurve::defaultProbability(double t1, double t2) const
{
    if (t1 < 0.0 || t2 < 0.0)
    {
        throw std::invalid_argument("Times must be non-negative.");
    }

    if (t2 < t1)
    {
        throw std::invalid_argument("t2 must be greater than or equal to t1.");
    }

    return survivalProbability(t1) - survivalProbability(t2);
}