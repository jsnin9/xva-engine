#include "exposure/ExposureProfile.h"
#include <stdexcept>

ExposureProfile::ExposureProfile(double expectedExposure)
    : expectedExposure_(expectedExposure)
{
    if (expectedExposure_ < 0.0)
    {
        throw std::invalid_argument("Expected exposure must be non-negative.");
    }
}

double ExposureProfile::expectedExposure() const
{
    return expectedExposure_;
}