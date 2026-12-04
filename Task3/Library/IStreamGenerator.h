#pragma once

#include "Generator.h"
#include <iosfwd>

namespace miit::algebra
{
using namespace std;

/** @brief Читает числа из переданного потока, например с клавиатуры. */
class IStreamGenerator : public Generator
{
private:
    /** @brief Поток, из которого берутся числа. */
    istream& input_;

public:
    /**
     * @brief Связать генератор с источником чисел.
     * @param input Поток ввода, которым управляет вызывающий код.
     */
    explicit IStreamGenerator(istream& input);

    /**
     * @brief Прочитать очередное целое число из потока.
     * @return Прочитанное число.
     * @throws runtime_error Если число прочитать не удалось.
     */
    int generate() const override;
};
}
