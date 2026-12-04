#pragma once

#include <cstddef>

namespace miit::algebra
{
using namespace std;

/**
 * @brief Общий интерфейс получения целых чисел для заполнения матрицы.
 */
class Generator
{
public:
    /** @brief Виртуальный деструктор базового класса. */
    virtual ~Generator() = default;

    /**
     * @brief Получить следующее целое число.
     * @return Число, созданное конкретным генератором.
     */
    virtual int generate() const = 0;
};
}
