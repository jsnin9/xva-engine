#pragma once

#include <string>
#include "market/MarketSnapshot.h"

class Trade
{
public:
    virtual ~Trade() = default;

    virtual double price(const MarketSnapshot& market) const = 0;
    virtual std::string tradeType() const = 0;
};