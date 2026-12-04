#pragma once

#include "Generator.h"
#include "Matrix.h"

namespace miit::algebra
{
using namespace std;

/**
 * @brief Общая основа заданий с матрицей.
 * @details Хранит собственную матрицу и ссылку на генератор чисел.
 */
class Exercise
{
protected:
    /** @brief Матрица, над которой работает конкретное задание. */
    Matrix<int> matrix_;

    /** @brief Источник значений для заполнения матрицы. */
    const Generator& generator_;

public:
    /**
     * @brief Сохранить исходную матрицу и генератор.
     * @param matrix Матрица для задания, копируется или перемещается внутрь.
     * @param generator Генератор, который должен существовать дольше задания.
     */
    Exercise(Matrix<int> matrix, const Generator& generator);

    /** @brief Виртуальный деструктор для корректной работы наследников. */
    virtual ~Exercise();

    /**
     * @brief Заполнить свою матрицу значениями генератора.
     */
    void fill();

    /**
     * @brief Получить результат или исходную матрицу без изменения.
     * @return Константная ссылка на матрицу.
     */
    const Matrix<int>& getMatrix() const;

    /**
     * @brief Выполнить математическую операцию конкретного задания.
     */
    virtual void solve() = 0;
};
}
