#pragma once

#include <string>
#include "products/Trade.h"

enum class OptionType
{
    Call,
    Put
};

class EuropeanOption : public Trade
{
public:
    EuropeanOption(double strike, double maturity, OptionType optionType);

    double price(const MarketSnapshot& market) const override;
    std::string tradeType() const override;

    double strike() const;
    double maturity() const;
    OptionType optionType() const;

private:
    double strike_;
    double maturity_;
    OptionType optionType_;
};