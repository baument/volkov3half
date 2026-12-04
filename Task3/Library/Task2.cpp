#include "Task2.h"
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace std;

namespace miit::algebra
{
Task2::Task2(Matrix<int> matrix, const Generator& generator)
    : Exercise(move(matrix), generator)
{
}

void Task2::solve()
{
    if (matrix_.rows() == 0 || matrix_.columns() == 0)
    {
        throw invalid_argument("Нельзя решать задачу с пустой матрицей");
    }

    // Находим максимальное значение во ВСЕЙ матрице.
    int maximum = matrix_.at(0, 0);
    for (size_t row = 0; row < matrix_.rows(); ++row)
    {
        for (size_t column = 0; column < matrix_.columns(); ++column)
        {
            if (matrix_.at(row, column) > maximum)
            {
                maximum = matrix_.at(row, column);
            }
        }
    }

    // Помечаем исходные столбцы, содержащие этот максимум.
    vector<bool> needsZeroColumn(matrix_.columns(), false);
    size_t count = 0;
    for (size_t column = 0; column < matrix_.columns(); ++column)
    {
        for (size_t row = 0; row < matrix_.rows(); ++row)
        {
            if (matrix_.at(row, column) == maximum)
            {
                needsZeroColumn[column] = true;
                ++count;
                break;
            }
        }
    }

    if (count > numeric_limits<size_t>::max() - matrix_.columns())
    {
        throw length_error("Слишком много новых столбцов");
    }

    // Создаём новую матрицу: вставка не меняет индексы исходных столбцов.
    Matrix<int> result(matrix_.rows(), matrix_.columns() + count, 0);
    size_t targetColumn = 0;

    for (size_t column = 0; column < matrix_.columns(); ++column)
    {
        for (size_t row = 0; row < matrix_.rows(); ++row)
        {
            result.at(row, targetColumn) = matrix_.at(row, column);
        }
        ++targetColumn;

        if (needsZeroColumn[column])
        {
            // Новый столбец уже заполнен нулями при создании result.
            ++targetColumn;
        }
    }

    matrix_ = move(result);
}
}
