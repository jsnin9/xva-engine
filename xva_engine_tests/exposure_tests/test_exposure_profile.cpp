#include "pch.h"
#include "exposure/ExposureProfile.h"

TEST(ExposureProfileTest, StoresExpectedExposureCorrectly)
{
    ExposureProfile profile(12.5);
    EXPECT_DOUBLE_EQ(profile.expectedExposure(), 12.5);
}

TEST(ExposureProfileTest, DefaultExpectedExposureIsZero)
{
    ExposureProfile profile;
    EXPECT_DOUBLE_EQ(profile.expectedExposure(), 0.0);
}

TEST(ExposureProfileTest, ThrowsIfExpectedExposureIsNegative)
{
    EXPECT_THROW(ExposureProfile(-1.0), std::invalid_argument);
}