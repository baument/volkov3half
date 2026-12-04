#include "ConstantGenerator.h"
#include "Exercise.h"
#include "IStreamGenerator.h"
#include "RandomGenerator.h"
#include "Task1.h"
#include "Task2.h"
#include "ZeroGenerator.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

using namespace std;

using namespace miit::algebra;

/** @brief Варианты заполнения матрицы из главного меню. */
enum class FillMode
{
    /** @brief Случайные целые числа. */
    Random = 1,

    /** @brief Ввод элементов с клавиатуры. */
    Keyboard = 2,

    /** @brief Заполнение нулями. */
    Zero = 3,

    /** @brief Заполнение одним выбранным числом. */
    Constant = 4
};

/**
 * @brief Прочитать целое число с повтором при неверном вводе.
 * @param prompt Подсказка для пользователя.
 * @return Целое число, введённое пользователем.
 * @throws runtime_error Если поток ввода закончился.
 */
int readInteger(const string& prompt)
{
    while (true)
    {
        cout << prompt;
        int value = 0;
        if (cin >> value)
        {
            return value;
        }
        if (cin.eof())
        {
            throw runtime_error("Ввод завершился");
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Нужно ввести целое число.\n";
    }
}

/**
 * @brief Вызвать решение через ссылку на базовый Exercise.
 * @param exercise Конкретный Task1 или Task2.
 * @param title Подпись результата.
 */
void showResult(Exercise& exercise, const string& title)
{
    // Из-за virtual вызывается solve() настоящего наследника.
    exercise.solve();
    cout << title << "\n" << exercise.getMatrix() << "\n\n";
}

/**
 * @brief Создать матрицу и независимо выполнить оба пункта варианта 5.
 * @param generator Способ получения чисел.
 * @param rows Количество строк.
 * @param columns Количество столбцов.
 */
void runTasks(const Generator& generator, const size_t rows, const size_t columns)
{
    Task1 first(Matrix<int>(rows, columns, generator), generator);
    cout << "Заполняем " << rows * columns << " элементов матрицы.\n";

    // Сохраняем исходную матрицу до решения любой из задач.
    Matrix<int> original = first.getMatrix();
    Task2 second(original, generator);

    cout << "\nИсходная матрица:\n" << original << "\n\n";
    showResult(first, "Задача 1. Максимум каждой строки меняет знак:");
    showResult(second, "Задача 2. После столбцов с общим максимумом вставлены нули:");
}

/**
 * @brief Точка входа в программу работы с матрицей.
 * @return 0 при успехе, 1 при ошибке или некорректном выборе.
 */
int main()
{
    try
    {
        const int rowCount = readInteger("Количество строк: ");
        const int columnCount = readInteger("Количество столбцов: ");
        if (rowCount <= 0 || columnCount <= 0 || rowCount > 30 || columnCount > 30)
        {
            cout << "Размеры должны быть от 1 до 30.\n";
            return 1;
        }

        cout << "\nВыбери заполнение:\n";
        cout << to_string(static_cast<int>(FillMode::Random)) << " — Случайные числа\n";
        cout << to_string(static_cast<int>(FillMode::Keyboard)) << " — С клавиатуры\n";
        cout << to_string(static_cast<int>(FillMode::Zero)) << " — Нули\n";
        cout << to_string(static_cast<int>(FillMode::Constant)) << " — Одно число\n";
        const int choice = readInteger("Пункт меню: ");
        const size_t rows = static_cast<size_t>(rowCount);
        const size_t columns = static_cast<size_t>(columnCount);

        switch (static_cast<FillMode>(choice))
        {
        case FillMode::Random:
        {
            const int minimum = readInteger("Минимальное число: ");
            const int maximum = readInteger("Максимальное число: ");
            RandomGenerator generator(minimum, maximum);
            runTasks(generator, rows, columns);
            break;
        }
        case FillMode::Keyboard:
        {
            cout << "Введи " << rows * columns << " целых чисел по строкам:\n";
            IStreamGenerator generator(cin);
            runTasks(generator, rows, columns);
            break;
        }
        case FillMode::Zero:
        {
            ZeroGenerator generator;
            runTasks(generator, rows, columns);
            break;
        }
        case FillMode::Constant:
        {
            const int value = readInteger("Число для заполнения: ");
            ConstantGenerator generator(value);
            runTasks(generator, rows, columns);
            break;
        }
        default:
            cout << "Нет такого пункта меню.\n";
            return 1;
        }
    }
    catch (const exception& error)
    {
        cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
