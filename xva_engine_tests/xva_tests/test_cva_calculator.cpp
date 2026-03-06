#include "pch.h"
#include "xva/CVACalculator.h"

TEST(CVACalculatorTest, CVAIsNonNegative)
{
    ExposureProfile exposureProfile(10.0);
    YieldCurve yieldCurve({ 1.0, 2.0, 5.0 }, { 0.02, 0.025, 0.03 });
    CreditCurve creditCurve(0.02);
    CVACalculator calculator;

    double cva = calculator.computeCVA(exposureProfile, yieldCurve, creditCurve, 1.0, 0.4);

    EXPECT_GE(cva, 0.0);
}

TEST(CVACalculatorTest, CVAIsZeroIfExposureIsZero)
{
    ExposureProfile exposureProfile(0.0);
    YieldCurve yieldCurve({ 1.0, 2.0, 5.0 }, { 0.02, 0.025, 0.03 });
    CreditCurve creditCurve(0.02);
    CVACalculator calculator;

    double cva = calculator.computeCVA(exposureProfile, yieldCurve, creditCurve, 1.0, 0.4);

    EXPECT_DOUBLE_EQ(cva, 0.0);
}

TEST(CVACalculatorTest, CVAIncreasesWithExposure)
{
    YieldCurve yieldCurve({ 1.0, 2.0, 5.0 }, { 0.02, 0.025, 0.03 });
    CreditCurve creditCurve(0.02);
    CVACalculator calculator;

    ExposureProfile lowExposure(5.0);
    ExposureProfile highExposure(15.0);

    double lowCva = calculator.computeCVA(lowExposure, yieldCurve, creditCurve, 1.0, 0.4);
    double highCva = calculator.computeCVA(highExposure, yieldCurve, creditCurve, 1.0, 0.4);

    EXPECT_GT(highCva, lowCva);
}

TEST(CVACalculatorTest, CVAIncreasesWhenRecoveryRateDecreases)
{
    ExposureProfile exposureProfile(10.0);
    YieldCurve yieldCurve({ 1.0, 2.0, 5.0 }, { 0.02, 0.025, 0.03 });
    CreditCurve creditCurve(0.02);
    CVACalculator calculator;

    double highRecovery = calculator.computeCVA(exposureProfile, yieldCurve, creditCurve, 1.0, 0.8);
    double lowRecovery = calculator.computeCVA(exposureProfile, yieldCurve, creditCurve, 1.0, 0.2);

    EXPECT_GT(lowRecovery, highRecovery);
}