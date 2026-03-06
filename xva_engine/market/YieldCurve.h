#pragma once
#include <vector>

class YieldCurve
{
public:
    YieldCurve(const std::vector<double>& times,
        const std::vector<double>& rates);

    double discount(double t) const;

private:
    std::vector<double> times_;
    std::vector<double> rates_;
};