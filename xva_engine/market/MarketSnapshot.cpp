#include "MarketSnapshot.h"
#include <stdexcept>

MarketSnapshot::MarketSnapshot(double spot, double rate, double volatility)
    : spot_(spot), rate_(rate), volatility_(volatility)
{
    if (spot_ <= 0.0)
    {
        throw std::invalid_argument("Spot must be strictly positive.");
    }

    if (volatility_ < 0.0)
    {
        throw std::invalid_argument("Volatility must be non-negative.");
    }
}

double MarketSnapshot::spot() const
{
    return spot_;
}

double MarketSnapshot::rate() const
{
    return rate_;
}

double MarketSnapshot::volatility() const
{
    return volatility_;
}