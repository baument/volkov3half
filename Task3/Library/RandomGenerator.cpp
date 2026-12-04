#include "RandomGenerator.h"
#include <stdexcept>

using namespace std;

namespace miit::algebra
{
RandomGenerator::RandomGenerator(const int minimum, const int maximum)
    : engine_(random_device{}()), distribution_(0, 0)
{
    if (minimum > maximum)
    {
        throw invalid_argument("Нижняя граница больше верхней");
    }

    distribution_ = uniform_int_distribution<int>(minimum, maximum);
}

int RandomGenerator::generate() const
{
    return distribution_(engine_);
}
}
