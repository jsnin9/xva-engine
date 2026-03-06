#pragma once

#include <vector>
#include "market/MarketSnapshot.h"
#include "simulation/RandomGenerator.h"

class MonteCarloEngine
{
public:
    explicit MonteCarloEngine(unsigned int seed = 42);

    std::vector<double> simulateTerminalSpots(
        const MarketSnapshot& market,
        double maturity,
        std::size_t numPaths) const;

private:
    unsigned int seed_;
};