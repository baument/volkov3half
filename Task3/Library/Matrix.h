#pragma once

#include "Generator.h"
#include <cstddef>
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace miit::algebra
{
using namespace std;

/**
 * @brief Двумерная матрица чисел типа T.
 * @tparam T Тип элементов, например int или double.
 * @details Для шаблонного класса методы определены в заголовочном файле:
 * компилятору нужно видеть их при создании Matrix<int> или Matrix<double>.
 */
template <class T>
class Matrix
{
    static_assert(is_arithmetic_v<T>, "Matrix<T> поддерживает числовые типы");

private:
    /** @brief Строки матрицы; каждая строка содержит свои элементы. */
    vector<vector<T>> data_;

public:
    /** @brief Создать пустую матрицу 0 x 0. */
    Matrix() = default;

    /**
     * @brief Создать матрицу нужного размера и заполнить начальным значением.
     * @param rows Количество строк.
     * @param columns Количество столбцов.
     * @param value Начальное значение каждого элемента.
     * @throws invalid_argument Если нулевая только одна из размерностей.
     */
    Matrix(size_t rows, size_t columns, const T& value = T{})
    {
        if ((rows == 0 && columns != 0) ||
            (rows != 0 && columns == 0))
        {
            throw invalid_argument("Размер матрицы должен быть 0x0 или положительным");
        }
        data_.assign(rows, vector<T>(columns, value));
    }

    /**
     * @brief Создать матрицу нужного размера и сразу заполнить генератором.
     * @param rows Количество строк.
     * @param columns Количество столбцов.
     * @param generator Источник значений для элементов матрицы.
     * @throws invalid_argument Если нулевая только одна из размерностей.
     * @throws runtime_error Если генератор не смог получить число.
     */
    Matrix(size_t rows, size_t columns, const Generator& generator)
        : Matrix(rows, columns)
    {
        fill(generator);
    }

    /** @brief Создать независимую копию матрицы. */
    Matrix(const Matrix&) = default;

    /** @brief Переместить содержимое другой матрицы. */
    Matrix(Matrix&&) noexcept = default;

    /** @brief Скопировать содержимое другой матрицы. */
    Matrix& operator=(const Matrix&) = default;

    /** @brief Переместить содержимое другой матрицы при присваивании. */
    Matrix& operator=(Matrix&&) noexcept = default;

    /** @brief Уничтожить матрицу и её элементы. */
    ~Matrix() = default;

    /**
     * @brief Получить количество строк.
     * @return Число строк матрицы.
     */
    size_t rows() const
    {
        return data_.size();
    }

    /**
     * @brief Получить количество столбцов.
     * @return Число столбцов матрицы.
     */
    size_t columns() const
    {
        if (data_.empty())
        {
            return 0;
        }
        else
        {
            return data_.front().size();
        }
    }

    /**
     * @brief Получить элемент с проверкой обоих индексов.
     * @param row Индекс строки, начиная с нуля.
     * @param column Индекс столбца, начиная с нуля.
     * @return Ссылка на элемент для чтения или изменения.
     * @throws out_of_range Если индекс выходит за границы.
     */
    T& at(size_t row, size_t column)
    {
        return data_.at(row).at(column);
    }

    /**
     * @brief Получить элемент константной матрицы с проверкой индексов.
     * @param row Индекс строки.
     * @param column Индекс столбца.
     * @return Константная ссылка на элемент.
     * @throws out_of_range Если индекс выходит за границы.
     */
    const T& at(size_t row, size_t column) const
    {
        return data_.at(row).at(column);
    }

    /**
     * @brief Получить строку по индексу: matrix[row][column].
     * @param row Индекс строки.
     * @return Ссылка на строку матрицы.
     * @throws out_of_range Если строки нет.
     * @warning Не меняйте размер возвращённой строки через resize/push_back.
     */
    vector<T>& operator[](size_t row)
    {
        return data_.at(row);
    }

    /**
     * @brief Получить строку константной матрицы.
     * @param row Индекс строки.
     * @return Константная ссылка на строку матрицы.
     * @throws out_of_range Если строки нет.
     */
    const vector<T>& operator[](size_t row) const
    {
        return data_.at(row);
    }

    /**
     * @brief Заполнить матрицу числами от генератора.
     * @param generator Источник очередных целых чисел.
     * @throws runtime_error Если генератор не смог получить число.
     */
    void fill(const Generator& generator)
    {
        for (vector<T>& row : data_)
        {
            for (T& element : row)
            {
                element = static_cast<T>(generator.generate());
            }
        }
    }

    /**
     * @brief Получить матрицу в виде текста.
     * @return Строки с числами, разделёнными пробелами.
     */
    string toString() const
    {
        ostringstream out;
        for (size_t row = 0; row < rows(); ++row)
        {
            for (size_t column = 0; column < columns(); ++column)
            {
                if (column != 0)
                {
                    out << ' ';
                }
                out << at(row, column);
            }
            if (row + 1 < rows())
            {
                out << '\n';
            }
        }
        return out.str();
    }

    /**
     * @brief Сравнить две матрицы по размеру и значениям.
     * @param other Матрица для сравнения.
     * @return true, если размеры и все элементы одинаковы.
     */
    bool equals(const Matrix& other) const
    {
        return data_ == other.data_;
    }
};

/**
 * @brief Вывести матрицу в переданный поток через оператор <<.
 * @tparam T Тип элементов матрицы.
 * @param out Поток вывода, например cout.
 * @param matrix Выводимая матрица.
 * @return Тот же поток для цепочки операций.
 */
template <class T>
ostream& operator<<(ostream& out, const Matrix<T>& matrix)
{
    out << matrix.toString();
    return out;
}

/**
 * @brief Прочитать элементы уже созданной матрицы через оператор >>.
 * @tparam T Тип элементов матрицы.
 * @param in Поток ввода.
 * @param matrix Матрица с заранее известными размерами.
 * @return Тот же поток, с состоянием ошибки при неудачном чтении.
 * @details При неудаче исходная матрица сохраняется без изменений.
 */
template <class T>
istream& operator>>(istream& in, Matrix<T>& matrix)
{
    Matrix<T> temporary = matrix;
    for (size_t row = 0; row < matrix.rows(); ++row)
    {
        for (size_t column = 0; column < matrix.columns(); ++column)
        {
            T value{};
            if (!(in >> value))
            {
                return in;
            }
            temporary.at(row, column) = value;
        }
    }
    matrix = move(temporary);
    return in;
}
}
