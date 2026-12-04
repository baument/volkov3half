#pragma once

#include "Generator.h"
#include <random>

namespace miit::algebra
{
using namespace std;

/** @brief Генератор случайных целых чисел в заданном диапазоне. */
class RandomGenerator : public Generator
{
private:
    /** @brief Движок генерации псевдослучайных чисел. */
    mutable mt19937 engine_;

    /** @brief Распределение чисел от minimum до maximum включительно. */
    mutable uniform_int_distribution<int> distribution_;

public:
    /**
     * @brief Настроить диапазон случайных чисел.
     * @param minimum Нижняя граница включительно.
     * @param maximum Верхняя граница включительно.
     * @throws invalid_argument Если minimum больше maximum.
     */
    RandomGenerator(const int minimum, const int maximum);

    /**
     * @brief Получить случайное число в заданном диапазоне.
     * @return Случайное целое число.
     */
    int generate() const override;
};
}
