#pragma once

#include "Exercise.h"

namespace miit::algebra
{
using namespace std;

/**
 * @brief Вариант 5, пункт 2: вставить нулевой столбец после каждого
 * исходного столбца, содержащего максимум всей матрицы.
 */
class Task2 : public Exercise
{
public:
    /**
     * @brief Создать второе задание для исходной матрицы.
     * @param matrix Исходная матрица.
     * @param generator Источник значений для метода fill().
     */
    Task2(Matrix<int> matrix, const Generator& generator);

    /**
     * @brief Построить матрицу с дополнительными нулевыми столбцами.
     * @throws invalid_argument Если матрица пуста.
     * @throws length_error Если новый размер недопустимо велик.
     */
    void solve() override;
};
}
