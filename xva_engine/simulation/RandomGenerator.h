#pragma once

#include <random>

class RandomGenerator
{
public:
    explicit RandomGenerator(unsigned int seed = 42);

    double nextStandardNormal();

private:
    std::mt19937 generator_;
    std::normal_distribution<double> normalDistribution_;
};