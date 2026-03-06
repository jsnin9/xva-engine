#pragma once

class ExposureProfile
{
public:
    explicit ExposureProfile(double expectedExposure = 0.0);

    double expectedExposure() const;

private:
    double expectedExposure_;
};