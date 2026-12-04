#pragma once

#include "Exercise.h"

namespace miit::algebra
{
using namespace std;

/**
 * @brief Вариант 5, пункт 1: изменить знак максимума каждой строки.
 * @details При нескольких равных максимумах меняется только первый.
 */
class Task1 : public Exercise
{
public:
    /**
     * @brief Создать первое задание для исходной матрицы.
     * @param matrix Исходная матрица.
     * @param generator Источник значений для метода fill().
     */
    Task1(Matrix<int> matrix, const Generator& generator);

    /**
     * @brief Поменять знак максимального элемента в каждой строке.
     * @throws invalid_argument Если матрица пуста.
     * @throws overflow_error Если максимум строки равен INT_MIN.
     */
    void solve() override;
};
}
