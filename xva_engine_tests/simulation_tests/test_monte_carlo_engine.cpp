#include "pch.h"
#include "simulation/MonteCarloEngine.h"

TEST(MonteCarloEngineTest, ReturnsCorrectNumberOfPaths)
{
    MarketSnapshot market(100.0, 0.02, 0.20);
    MonteCarloEngine engine(42);

    auto spots = engine.simulateTerminalSpots(market, 1.0, 1000);

    EXPECT_EQ(spots.size(), 1000);
}

TEST(MonteCarloEngineTest, SimulatedSpotsArePositive)
{
    MarketSnapshot market(100.0, 0.02, 0.20);
    MonteCarloEngine engine(42);

    auto spots = engine.simulateTerminalSpots(market, 1.0, 1000);

    for (double s : spots)
    {
        EXPECT_GT(s, 0.0);
    }
}

TEST(MonteCarloEngineTest, AtZeroMaturityAllSpotsEqualInitialSpot)
{
    MarketSnapshot market(100.0, 0.02, 0.20);
    MonteCarloEngine engine(42);

    auto spots = engine.simulateTerminalSpots(market, 0.0, 100);

    for (double s : spots)
    {
        EXPECT_DOUBLE_EQ(s, 100.0);
    }
}