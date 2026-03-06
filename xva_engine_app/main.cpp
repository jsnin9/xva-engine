#include <iostream>

#include "market/YieldCurve.h"
#include "market/CreditCurve.h"
#include "market/MarketSnapshot.h"
#include "products/EuropeanOption.h"
#include "exposure/ExposureEngine.h"
#include "xva/CVACalculator.h"

int main()
{
    try
    {
        YieldCurve yieldCurve({ 1.0, 2.0, 5.0 }, { 0.02, 0.025, 0.03 });
        CreditCurve creditCurve(0.02);
        MarketSnapshot market(100.0, 0.02, 0.20);

        EuropeanOption option(100.0, 1.0, OptionType::Call);

        ExposureEngine exposureEngine(42);
        ExposureProfile exposureProfile = exposureEngine.computeExpectedExposure(option, market, 10000);

        CVACalculator cvaCalculator;
        double cva = cvaCalculator.computeCVA(
            exposureProfile,
            yieldCurve,
            creditCurve,
            option.maturity(),
            0.4);

        std::cout << "===== XVA Engine Demo =====" << std::endl;
        std::cout << "Option type           : " << option.tradeType() << std::endl;
        std::cout << "Expected Exposure     : " << exposureProfile.expectedExposure() << std::endl;
        std::cout << "CVA                   : " << cva << std::endl;

        return 0;
    }
    catch (const std::exception& ex)
    {
        std::cerr << "Error: " << ex.what() << std::endl;
        return 1;
    }
}