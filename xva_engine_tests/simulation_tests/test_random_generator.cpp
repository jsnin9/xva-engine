#include "pch.h"
#include "simulation/RandomGenerator.h"

TEST(RandomGeneratorTest, GeneratesFiniteNumbers)
{
    RandomGenerator rng(42);

    for (int i = 0; i < 100; ++i)
    {
        double z = rng.nextStandardNormal();
        EXPECT_TRUE(std::isfinite(z));
    }
}

TEST(RandomGeneratorTest, SameSeedGivesSameSequence)
{
    RandomGenerator rng1(42);
    RandomGenerator rng2(42);

    for (int i = 0; i < 10; ++i)
    {
        EXPECT_DOUBLE_EQ(rng1.nextStandardNormal(), rng2.nextStandardNormal());
    }
}