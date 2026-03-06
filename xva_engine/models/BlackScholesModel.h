#pragma once

#include "products/EuropeanOption.h"
#include "market/MarketSnapshot.h"

class BlackScholesModel
{
public:
    double price(const EuropeanOption& option, const MarketSnapshot& market) const;
};