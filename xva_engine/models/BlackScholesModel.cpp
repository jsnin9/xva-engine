#include "models/BlackScholesModel.h"
#include <cmath>
#include <algorithm>

namespace
{
    double normalCdf(double x)
    {
        return 0.5 * std::erfc(-x / std::sqrt(2.0));
    }
}

double BlackScholesModel::price(const EuropeanOption& option, const MarketSnapshot& market) const
{
    const double S = market.spot();
    const double r = market.rate();
    const double sigma = market.volatility();
    const double K = option.strike();
    const double T = option.maturity();

    if (T == 0.0)
    {
        if (option.optionType() == OptionType::Call)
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

        if (option.optionType() == OptionType::Call)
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

    if (option.optionType() == OptionType::Call)
    {
        return S * normalCdf(d1) - K * std::exp(-r * T) * normalCdf(d2);
    }
    else
    {
        return K * std::exp(-r * T) * normalCdf(-d2) - S * normalCdf(-d1);
    }
}