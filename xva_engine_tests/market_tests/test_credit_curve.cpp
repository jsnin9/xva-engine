#include "pch.h"
#include "market/CreditCurve.h"

TEST(CreditCurveTest, SurvivalProbabilityAtZeroIsOne)
{
    CreditCurve curve(0.02);
    EXPECT_DOUBLE_EQ(curve.survivalProbability(0.0), 1.0);
}

TEST(CreditCurveTest, SurvivalProbabilityDecreasesWithTime)
{
    CreditCurve curve(0.02);
    EXPECT_GT(curve.survivalProbability(1.0), curve.survivalProbability(5.0));
}

TEST(CreditCurveTest, DefaultProbabilityIsPositive)
{
    CreditCurve curve(0.02);
    EXPECT_GE(curve.defaultProbability(1.0, 2.0), 0.0);
}

TEST(CreditCurveTest, DefaultProbabilityIsZeroOnEmptyInterval)
{
    CreditCurve curve(0.02);
    EXPECT_DOUBLE_EQ(curve.defaultProbability(2.0, 2.0), 0.0);
}