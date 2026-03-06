#include "simulation/RandomGenerator.h"

RandomGenerator::RandomGenerator(unsigned int seed)
    : generator_(seed), normalDistribution_(0.0, 1.0)
{
}

double RandomGenerator::nextStandardNormal()
{
    return normalDistribution_(generator_);
}