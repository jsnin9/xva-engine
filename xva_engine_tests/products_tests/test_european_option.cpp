#include "pch.h"
#include "products/EuropeanOption.h"
#include "market/MarketSnapshot.h"

TEST(EuropeanOptionTest, CallPriceIsPositive)
{
    MarketSnapshot market(100.0, 0.02, 0.20);
    EuropeanOption option(100.0, 1.0, OptionType::Call);

    EXPECT_GT(option.price(market), 0.0);
}

TEST(EuropeanOptionTest, PutPriceIsPositive)
{
    MarketSnapshot market(100.0, 0.02, 0.20);
    EuropeanOption option(100.0, 1.0, OptionType::Put);

    EXPECT_GT(option.price(market), 0.0);
}

TEST(EuropeanOptionTest, CallPriceIncreasesWithSpot)
{
    MarketSnapshot lowMarket(90.0, 0.02, 0.20);
    MarketSnapshot highMarket(110.0, 0.02, 0.20);
    EuropeanOption option(100.0, 1.0, OptionType::Call);

    EXPECT_GT(option.price(highMarket), option.price(lowMarket));
}

TEST(EuropeanOptionTest, CallPriceDecreasesWithStrike)
{
    MarketSnapshot market(100.0, 0.02, 0.20);
    EuropeanOption lowStrike(90.0, 1.0, OptionType::Call);
    EuropeanOption highStrike(110.0, 1.0, OptionType::Call);

    EXPECT_GT(lowStrike.price(market), highStrike.price(market));
}

TEST(EuropeanOptionTest, TradeTypeIsCorrect)
{
    EuropeanOption option(100.0, 1.0, OptionType::Call);
    EXPECT_EQ(option.tradeType(), "EuropeanOption");
}