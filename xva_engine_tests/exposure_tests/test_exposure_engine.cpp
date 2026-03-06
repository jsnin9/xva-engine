#include "pch.h"
#include "exposure/ExposureEngine.h"

TEST(ExposureEngineTest, ExpectedExposureIsNonNegativeForCall)
{
    MarketSnapshot market(100.0, 0.02, 0.20);
    EuropeanOption option(100.0, 1.0, OptionType::Call);
    ExposureEngine engine(42);

    ExposureProfile profile = engine.computeExpectedExposure(option, market, 1000);

    EXPECT_GE(profile.expectedExposure(), 0.0);
}

TEST(ExposureEngineTest, ExpectedExposureIsNonNegativeForPut)
{
    MarketSnapshot market(100.0, 0.02, 0.20);
    EuropeanOption option(100.0, 1.0, OptionType::Put);
    ExposureEngine engine(42);

    ExposureProfile profile = engine.computeExpectedExposure(option, market, 1000);

    EXPECT_GE(profile.expectedExposure(), 0.0);
}

TEST(ExposureEngineTest, ExpectedExposureIsPositiveForAtTheMoneyCall)
{
    MarketSnapshot market(100.0, 0.02, 0.20);
    EuropeanOption option(100.0, 1.0, OptionType::Call);
    ExposureEngine engine(42);

    ExposureProfile profile = engine.computeExpectedExposure(option, market, 10000);

    EXPECT_GT(profile.expectedExposure(), 0.0);
}