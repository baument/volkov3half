#include "ConstantGenerator.h"

using namespace std;

namespace miit::algebra
{
ConstantGenerator::ConstantGenerator(const int value)
    : value_(value)
{
}

int ConstantGenerator::generate() const
{
    return value_;
}
}
