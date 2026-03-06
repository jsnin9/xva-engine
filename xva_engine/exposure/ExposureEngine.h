#pragma once

#include "exposure/ExposureProfile.h"
#include "products/EuropeanOption.h"
#include "market/MarketSnapshot.h"
#include "simulation/MonteCarloEngine.h"

class ExposureEngine
{
public:
    explicit ExposureEngine(unsigned int seed = 42);

    ExposureProfile computeExpectedExposure(
        const EuropeanOption& option,
        const MarketSnapshot& market,
        std::size_t numPaths) const;

private:
    MonteCarloEngine monteCarloEngine_;
};