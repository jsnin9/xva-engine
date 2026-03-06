#include "products/EuropeanOption.h"
#include <cmath>
#include <stdexcept>

namespace
{
    double normalCdf(double x)
    {
        return 0.5 * std::erfc(-x / std::sqrt(2.0));
    }
}

EuropeanOption::EuropeanOption(double strike, double maturity, OptionType optionType)
    : strike_(strike), maturity_(maturity), optionType_(optionType)
{
    if (strike_ <= 0.0)
    {
        throw std::invalid_argument("Strike must be strictly positive.");
    }

    if (maturity_ < 0.0)
    {
        throw std::invalid_argument("Maturity must be non-negative.");
    }
}

double EuropeanOption::price(const MarketSnapshot& market) const
{
    const double S = market.spot();
    const double r = market.rate();
    const double sigma = market.volatility();
    const double K = strike_;
    const double T = maturity_;

    if (T == 0.0)
    {
        if (optionType_ == OptionType::Call)
        {
            return std::max(S - K, 0.0);
        }
        else
        {
            return std::max(K - S, 0.0);
        }
    }

    if (sigma == 0.0)
    {
        const double forwardIntrinsic = S - K * std::exp(-r * T);

        if (optionType_ == OptionType::Call)
        {
            return std::max(forwardIntrinsic, 0.0);
        }
        else
        {
            return std::max(-forwardIntrinsic, 0.0);
        }
    }

    const double sqrtT = std::sqrt(T);
    const double d1 = (std::log(S / K) + (r + 0.5 * sigma * sigma) * T) / (sigma * sqrtT);
    const double d2 = d1 - sigma * sqrtT;

    if (optionType_ == OptionType::Call)
    {
        return S * normalCdf(d1) - K * std::exp(-r * T) * normalCdf(d2);
    }
    else
    {
        return K * std::exp(-r * T) * normalCdf(-d2) - S * normalCdf(-d1);
    }
}

std::string EuropeanOption::tradeType() const
{
    return "EuropeanOption";
}

double EuropeanOption::strike() const
{
    return strike_;
}

double EuropeanOption::maturity() const
{
    return maturity_;
}

OptionType EuropeanOption::optionType() const
{
    return optionType_;
}