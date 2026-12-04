#pragma once

#include "Generator.h"

namespace miit::algebra
{
using namespace std;

/** @brief Генератор, который всегда выдаёт заданное число. */
class ConstantGenerator : public Generator
{
private:
    /** @brief Число для заполнения всех элементов матрицы. */
    int value_;

public:
    /**
     * @brief Запомнить число для заполнения.
     * @param value Число, которое нужно повторять.
     */
    explicit ConstantGenerator(const int value);

    /**
     * @brief Получить заданное число.
     * @return Число, переданное в конструктор.
     */
    int generate() const override;
};
}
