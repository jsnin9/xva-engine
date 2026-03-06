#include "pch.h"
#include "market/MarketSnapshot.h"

TEST(MarketSnapshotTest, StoresSpotCorrectly)
{
    MarketSnapshot snapshot(100.0, 0.02, 0.25);
    EXPECT_DOUBLE_EQ(snapshot.spot(), 100.0);
}

TEST(MarketSnapshotTest, StoresRateCorrectly)
{
    MarketSnapshot snapshot(100.0, 0.02, 0.25);
    EXPECT_DOUBLE_EQ(snapshot.rate(), 0.02);
}

TEST(MarketSnapshotTest, StoresVolatilityCorrectly)
{
    MarketSnapshot snapshot(100.0, 0.02, 0.25);
    EXPECT_DOUBLE_EQ(snapshot.volatility(), 0.25);
}

TEST(MarketSnapshotTest, ThrowsIfSpotIsNonPositive)
{
    EXPECT_THROW(MarketSnapshot(0.0, 0.02, 0.25), std::invalid_argument);
}

TEST(MarketSnapshotTest, ThrowsIfVolatilityIsNegative)
{
    EXPECT_THROW(MarketSnapshot(100.0, 0.02, -0.10), std::invalid_argument);
}