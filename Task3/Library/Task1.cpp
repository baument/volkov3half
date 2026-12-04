#include "Task1.h"
#include <limits>
#include <stdexcept>
#include <utility>

using namespace std;

namespace miit::algebra
{
Task1::Task1(Matrix<int> matrix, const Generator& generator)
    : Exercise(move(matrix), generator)
{
}

void Task1::solve()
{
    if (matrix_.rows() == 0 || matrix_.columns() == 0)
    {
        throw invalid_argument("Нельзя решать задачу с пустой матрицей");
    }

    // Работаем с копией: при ошибке исходная матрица не изменится.
    Matrix<int> result = matrix_;

    for (size_t row = 0; row < result.rows(); ++row)
    {
        size_t maximumColumn = 0;

        // Ищем первое в строке вхождение максимального числа.
        for (size_t column = 1; column < result.columns(); ++column)
        {
            if (result.at(row, column) > result.at(row, maximumColumn))
            {
                maximumColumn = column;
            }
        }

        const int maximum = result.at(row, maximumColumn);
        if (maximum == numeric_limits<int>::min())
        {
            throw overflow_error("Нельзя поменять знак минимального int");
        }
        result.at(row, maximumColumn) = -maximum;
    }

    matrix_ = move(result);
}
}
