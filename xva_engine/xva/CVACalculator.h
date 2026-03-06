#pragma once

#include "market/YieldCurve.h"
#include "market/CreditCurve.h"
#include "exposure/ExposureProfile.h"

class CVACalculator
{
public:
    double computeCVA(
        const ExposureProfile& exposureProfile,
        const YieldCurve& yieldCurve,
        const CreditCurve& creditCurve,
        double maturity,
        double recoveryRate) const;
};