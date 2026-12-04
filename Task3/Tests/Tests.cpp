#include "ConstantGenerator.h"
#include "Exercise.h"
#include "Generator.h"
#include "IStreamGenerator.h"
#include "Matrix.h"
#include "RandomGenerator.h"
#include "Task1.h"
#include "Task2.h"
#include "ZeroGenerator.h"

#include <climits>
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

using namespace std;

using namespace miit::algebra;

/** @brief Количество выполненных проверок. */
static size_t checksCount = 0;

/**
 * @brief Проверить условие и объяснить ошибку при неудаче.
 * @param condition Проверяемое утверждение.
 * @param message Пояснение к проверке.
 * @throws runtime_error Если условие не выполнено.
 */
void check(bool condition, const string& message)
{
    ++checksCount;
    if (!condition)
    {
        throw runtime_error("Ошибка теста: " + message);
    }
}

/**
 * @brief Проверить, что действие выбрасывает исключение нужного типа.
 * @tparam Exception Ожидаемый тип исключения.
 * @tparam Action Тип переданного действия.
 * @param action Действие, которое должно завершиться ошибкой.
 * @param message Пояснение к проверке.
 */
template <class Exception, class Action>
void checkThrows(Action action, const string& message)
{
    bool received = false;
    try
    {
        action();
    }
    catch (const Exception&)
    {
        received = true;
    }
    check(received, message);
}

/**
 * @brief Построить целочисленную матрицу из указанных строк.
 * @param values Список строк с целыми числами.
 * @return Матрица, заполненная переданными значениями.
 * @throws invalid_argument Если строки имеют разную длину.
 */
Matrix<int> makeMatrix(initializer_list<initializer_list<int>> values)
{
    if (values.size() == 0)
    {
        return Matrix<int>();
    }

    const size_t width = values.begin()->size();
    if (width == 0)
    {
        throw invalid_argument("Пустая строка матрицы");
    }

    Matrix<int> matrix(values.size(), width);
    size_t row = 0;
    for (const auto& line : values)
    {
        if (line.size() != width)
        {
            throw invalid_argument("Строки имеют разную длину");
        }
        size_t column = 0;
        for (int value : line)
        {
            matrix.at(row, column) = value;
            ++column;
        }
        ++row;
    }
    return matrix;
}

/** @brief Проверить все виды генераторов и полиморфизм Generator. */
void testGenerators()
{
    ZeroGenerator zero;
    Generator& zeroBase = zero;
    check(zero.generate() == 0, "ZeroGenerator возвращает 0");
    check(zeroBase.generate() == 0, "Виртуальный вызов Generator::generate");

    ConstantGenerator constant(-12);
    check(constant.generate() == -12, "ConstantGenerator возвращает заданное число");
    check(constant.generate() == -12, "ConstantGenerator повторяет число");

    RandomGenerator fixed(7, 7);
    check(fixed.generate() == 7, "RandomGenerator: нижняя граница");
    check(fixed.generate() == 7, "RandomGenerator: верхняя граница");

    RandomGenerator random(-4, 4);
    for (int i = 0; i < 20; ++i)
    {
        const int value = random.generate();
        check(value >= -4 && value <= 4, "RandomGenerator: число в пределах диапазона");
    }
    checkThrows<invalid_argument>(
        []()
        {
            RandomGenerator bad(3, 2);
        },
        "Неправильные границы RandomGenerator");

    istringstream input("10 -25");
    IStreamGenerator stream(input);
    check(stream.generate() == 10, "IStreamGenerator: первое число");
    check(stream.generate() == -25, "IStreamGenerator: второе число");
    checkThrows<runtime_error>(
        [&]()
        {
            stream.generate();
        },
        "IStreamGenerator: конец ввода");

    istringstream invalid("abc");
    IStreamGenerator invalidStream(invalid);
    checkThrows<runtime_error>(
        [&]()
        {
            invalidStream.generate();
        },
        "IStreamGenerator: нечисловой ввод");
}

/** @brief Проверить конструкторы, операторы, индексацию и методы Matrix<T>. */
void testMatrix()
{
    Matrix<int> empty;
    check(empty.rows() == 0, "Конструктор Matrix() создаёт 0 строк");
    check(empty.columns() == 0, "Конструктор Matrix() создаёт 0 столбцов");
    check(empty.toString().empty(), "Пустая матрица превращается в пустую строку");

    Matrix<int> alsoEmpty(0, 0);
    check(empty.equals(alsoEmpty), "Сравнение двух пустых матриц");

    checkThrows<invalid_argument>(
        []()
        {
            Matrix<int> bad(0, 2);
        },
        "Неверный размер 0x2");
    checkThrows<invalid_argument>(
        []()
        {
            Matrix<int> bad(2, 0);
        },
        "Неверный размер 2x0");

    Matrix<int> matrix(2, 3, 7);
    check(matrix.rows() == 2, "Размерность по строкам");
    check(matrix.columns() == 3, "Размерность по столбцам");
    check(matrix.at(0, 0) == 7, "Конструктор заполняет значением");
    check(matrix.at(1, 2) == 7, "Последний элемент заполнен");

    matrix[0][1] = 9;
    check(matrix.at(0, 1) == 9, "Изменение через operator[]");
    matrix.at(1, 2) = -2;
    check(matrix[1][2] == -2, "Изменение через at и чтение через []");

    const Matrix<int>& constMatrix = matrix;
    check(constMatrix[0][1] == 9, "Константный operator[]");
    check(constMatrix.at(1, 2) == -2, "Константный at");

    checkThrows<out_of_range>(
        [&]()
        {
            matrix.at(3, 0);
        },
        "at: ошибочный индекс строки");
    checkThrows<out_of_range>(
        [&]()
        {
            matrix.at(0, 9);
        },
        "at: ошибочный индекс столбца");
    checkThrows<out_of_range>(
        [&]()
        {
            matrix[10];
        },
        "operator[]: ошибочный индекс строки");

    Matrix<int> copy(matrix);
    check(copy.equals(matrix), "Копирующий конструктор");
    copy.at(0, 0) = 99;
    check(matrix.at(0, 0) == 7, "Копия не меняет оригинал");
    check(!copy.equals(matrix), "equals на разных элементах");

    Matrix<int> assigned;
    assigned = matrix;
    check(assigned.equals(matrix), "Копирующее присваивание");

    Matrix<int> moved(move(copy));
    check(moved.at(0, 0) == 99, "Перемещающий конструктор");

    Matrix<int> movedAssigned;
    movedAssigned = move(moved);
    check(movedAssigned.at(0, 0) == 99, "Перемещающее присваивание");

    check(matrix.toString() == "7 9 7\n7 7 -2", "toString выводит все значения");
    ostringstream output;
    output << matrix;
    check(output.str() == matrix.toString(), "Оператор << выводит матрицу");

    Matrix<int> entered(2, 2, 5);
    istringstream numbers("1 2 3 4");
    numbers >> entered;
    check(entered.equals(makeMatrix({{1, 2}, {3, 4}})), "Оператор >> читает матрицу");

    Matrix<int> unchanged(2, 2, 8);
    istringstream incomplete("1 2 3");
    incomplete >> unchanged;
    check(incomplete.fail(), "Оператор >> сообщает о неполном вводе");
    check(unchanged.equals(Matrix<int>(2, 2, 8)), "Ошибка >> не портит матрицу");

    ZeroGenerator zero;
    matrix.fill(zero);
    check(matrix.equals(Matrix<int>(2, 3, 0)), "Matrix::fill с ZeroGenerator");

    ConstantGenerator constant(4);
    matrix.fill(constant);
    check(matrix.equals(Matrix<int>(2, 3, 4)), "Matrix::fill с ConstantGenerator");

    Matrix<double> fractional(1, 2, 2.5);
    check(fractional.at(0, 1) == 2.5, "Matrix<double> — шаблонный класс");
    check(fractional.toString() == "2.5 2.5", "Matrix<double>::toString");
    istringstream doubleInput("3.5 -1.25");
    doubleInput >> fractional;
    check(fractional.at(0, 0) == 3.5, "Оператор >> для Matrix<double>");
    check(fractional.at(0, 1) == -1.25, "Чтение второго double");

    checkThrows<invalid_argument>(
        []()
        {
            makeMatrix({{1, 2}, {3}});
        },
        "Не допускаем неправильную матрицу в тестах");
}

/** @brief Проверить первое задание: знак максимума каждой строки. */
void testTask1()
{
    ZeroGenerator generator;
    Task1 task(makeMatrix({{2, 5, 1}, {7, 3, 9}, {4, 8, 6}}), generator);
    task.solve();
    check(task.getMatrix().equals(makeMatrix({{2, -5, 1}, {7, 3, -9}, {4, -8, 6}})),
          "Task1: пример варианта 5");

    Task1 tie(makeMatrix({{9, 9, -3}, {-5, -2, -4}}), generator);
    tie.solve();
    check(tie.getMatrix().equals(makeMatrix({{-9, 9, -3}, {-5, 2, -4}})),
          "Task1: повторяющиеся максимумы и отрицательные числа");

    Task1 single(makeMatrix({{0}}), generator);
    single.solve();
    check(single.getMatrix().at(0, 0) == 0, "Task1: нулевая матрица 1x1");

    Task1 empty(Matrix<int>(), generator);
    checkThrows<invalid_argument>(
        [&]()
        {
            empty.solve();
        },
        "Task1: нельзя решать пустую матрицу");

    Task1 overflow(makeMatrix({{INT_MIN}}), generator);
    checkThrows<overflow_error>(
        [&]()
        {
            overflow.solve();
        },
        "Task1: нельзя изменить знак INT_MIN");
    check(overflow.getMatrix().at(0, 0) == INT_MIN,
          "Task1: при исключении исходные данные сохранены");
}

/** @brief Проверить второе задание: добавление столбцов с нулями. */
void testTask2()
{
    ZeroGenerator generator;
    Task2 task(makeMatrix({{2, 5, 1}, {7, 3, 9}, {4, 8, 6}}), generator);
    task.solve();
    check(task.getMatrix().equals(makeMatrix({{2, 5, 1, 0}, {7, 3, 9, 0}, {4, 8, 6, 0}})),
          "Task2: пример варианта 5");

    Task2 ties(makeMatrix({{1, 9, 2}, {9, 4, 3}}), generator);
    ties.solve();
    check(ties.getMatrix().equals(makeMatrix({{1, 0, 9, 0, 2}, {9, 0, 4, 0, 3}})),
          "Task2: максимум в разных столбцах");

    Task2 sameColumn(makeMatrix({{9, 1}, {9, 2}}), generator);
    sameColumn.solve();
    check(sameColumn.getMatrix().equals(makeMatrix({{9, 0, 1}, {9, 0, 2}})),
          "Task2: максимум повторяется в одном столбце");

    Task2 negative(makeMatrix({{-3, -9}, {-1, -8}}), generator);
    negative.solve();
    check(negative.getMatrix().equals(makeMatrix({{-3, 0, -9}, {-1, 0, -8}})),
          "Task2: максимум может быть отрицательным");

    Task2 one(makeMatrix({{0}}), generator);
    one.solve();
    check(one.getMatrix().equals(makeMatrix({{0, 0}})), "Task2: матрица 1x1");

    Task2 empty(Matrix<int>(), generator);
    checkThrows<invalid_argument>(
        [&]()
        {
            empty.solve();
        },
        "Task2: нельзя решать пустую матрицу");
}

/** @brief Проверить Exercise::fill и виртуальный вызов solve. */
void testExercise()
{
    ConstantGenerator generator(3);
    Task1 task(Matrix<int>(2, 2), generator);
    Exercise& exercise = task;

    exercise.fill();
    check(exercise.getMatrix().equals(Matrix<int>(2, 2, 3)),
          "Exercise::fill заполняет собственную матрицу");
    exercise.solve();
    check(exercise.getMatrix().equals(makeMatrix({{-3, 3}, {-3, 3}})),
          "Виртуальный вызов solve через Exercise&");

    Task2 second(makeMatrix({{1, 5}, {2, 3}}), generator);
    Exercise& secondBase = second;
    secondBase.solve();
    check(secondBase.getMatrix().equals(makeMatrix({{1, 5, 0}, {2, 3, 0}})),
          "Виртуальный вызов solve у второго наследника");
}

/**
 * @brief Запустить все тесты библиотеки.
 * @return 0, если каждая проверка прошла; 1 при ошибке.
 */
int main()
{
    try
    {
        testGenerators();
        testMatrix();
        testTask1();
        testTask2();
        testExercise();
    }
    catch (const exception& error)
    {
        cerr << error.what() << '\n';
        return 1;
    }

    cout << "Все проверки пройдены. Проверок: " << checksCount << '\n';
    return 0;
}
