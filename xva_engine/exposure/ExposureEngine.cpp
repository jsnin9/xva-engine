#include "exposure/ExposureEngine.h"
#include <algorithm>
#include <stdexcept>

ExposureEngine::ExposureEngine(unsigned int seed)
    : monteCarloEngine_(seed)
{
}

ExposureProfile ExposureEngine::computeExpectedExposure(
    const EuropeanOption& option,
    const MarketSnapshot& market,
    std::size_t numPaths) const
{
    if (numPaths == 0)
    {
        throw std::invalid_argument("Number of paths must be positive.");
    }

    const double maturity = option.maturity();
    const auto terminalSpots = monteCarloEngine_.simulateTerminalSpots(market, maturity, numPaths);

    double exposureSum = 0.0;

    for (double spot : terminalSpots)
    {
        double payoff = 0.0;

        if (option.optionType() == OptionType::Call)
        {
            payoff = std::max(spot - option.strike(), 0.0);
        }
        else
        {
            payoff = std::max(option.strike() - spot, 0.0);
        }

        const double exposure = std::max(payoff, 0.0);
        exposureSum += exposure;
    }

    const double expectedExposure = exposureSum / static_cast<double>(numPaths);
    return ExposureProfile(expectedExposure);
}