#include "simulation/MonteCarloEngine.h"
#include <cmath>
#include <stdexcept>

MonteCarloEngine::MonteCarloEngine(unsigned int seed)
    : seed_(seed)
{
}

std::vector<double> MonteCarloEngine::simulateTerminalSpots(
    const MarketSnapshot& market,
    double maturity,
    std::size_t numPaths) const
{
    if (maturity < 0.0)
    {
        throw std::invalid_argument("Maturity must be non-negative.");
    }

    if (numPaths == 0)
    {
        throw std::invalid_argument("Number of paths must be positive.");
    }

    const double S0 = market.spot();
    const double r = market.rate();
    const double sigma = market.volatility();

    RandomGenerator rng(seed_);
    std::vector<double> spots;
    spots.reserve(numPaths);

    if (maturity == 0.0)
    {
        for (std::size_t i = 0; i < numPaths; ++i)
        {
            spots.push_back(S0);
        }
        return spots;
    }

    const double drift = (r - 0.5 * sigma * sigma) * maturity;
    const double diffusionScale = sigma * std::sqrt(maturity);

    for (std::size_t i = 0; i < numPaths; ++i)
    {
        const double z = rng.nextStandardNormal();
        const double ST = S0 * std::exp(drift + diffusionScale * z);
        spots.push_back(ST);
    }

    return spots;
}