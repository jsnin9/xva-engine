#include "xva/CVACalculator.h"
#include <stdexcept>

double CVACalculator::computeCVA(
    const ExposureProfile& exposureProfile,
    const YieldCurve& yieldCurve,
    const CreditCurve& creditCurve,
    double maturity,
    double recoveryRate) const
{
    if (maturity < 0.0)
    {
        throw std::invalid_argument("Maturity must be non-negative.");
    }

    if (recoveryRate < 0.0 || recoveryRate > 1.0)
    {
        throw std::invalid_argument("Recovery rate must be between 0 and 1.");
    }

    const double ee = exposureProfile.expectedExposure();
    const double df = yieldCurve.discount(maturity);
    const double pd = creditCurve.defaultProbability(0.0, maturity);
    const double lgd = 1.0 - recoveryRate;

    return lgd * ee * pd * df;
}