#include "IStreamGenerator.h"
#include <istream>
#include <stdexcept>

using namespace std;

namespace miit::algebra
{
IStreamGenerator::IStreamGenerator(istream& input)
    : input_(input)
{
}

int IStreamGenerator::generate() const
{
    int value = 0;
    if (!(input_ >> value))
    {
        throw runtime_error("Не удалось прочитать целое число");
    }
    return value;
}
}
