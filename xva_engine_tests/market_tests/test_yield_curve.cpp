#include "pch.h"
#include "market/YieldCurve.h"

TEST(YieldCurveTest, DiscountAtZeroIsOne)
{
    YieldCurve curve({ 1.0, 2.0, 5.0 }, { 0.02, 0.025, 0.03 });
    EXPECT_DOUBLE_EQ(curve.discount(0.0), 1.0);
}

TEST(YieldCurveTest, DiscountFactorIsBelowOneForPositiveTime)
{
    YieldCurve curve({ 1.0, 2.0, 5.0 }, { 0.02, 0.025, 0.03 });
    EXPECT_LT(curve.discount(2.0), 1.0);
}

TEST(YieldCurveTest, DiscountFactorDecreasesWithTime)
{
    YieldCurve curve({ 1.0, 2.0, 5.0 }, { 0.02, 0.025, 0.03 });
    EXPECT_GT(curve.discount(1.0), curve.discount(5.0));
}