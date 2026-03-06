#pragma once

class CreditCurve
{
public:
    explicit CreditCurve(double hazardRate);

    double survivalProbability(double t) const;
    double defaultProbability(double t1, double t2) const;

private:
    double hazardRate_;
};