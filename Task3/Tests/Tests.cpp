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
 * @brief Сравнить два значения и выдать понятную ошибку.
 * @tparam T Тип сравниваемых значений.
 * @param expected Ожидаемое значение.
 * @param actual Фактическое значение.
 * @param message Пояснение к проверке.
 */
template <class T>
void AreEqual(const T& expected, const T& actual, const string& message)
{
    check(expected == actual, message);
}

/**
 * @brief Сравнить две матрицы через их метод equals().
 * @tparam T Тип элементов матриц.
 * @param expected Ожидаемая матрица.
 * @param actual Фактическая матрица.
 * @param message Пояснение к проверке.
 */
template <class T>
void AreEqual(const Matrix<T>& expected, const Matrix<T>& actual, const string& message)
{
    check(expected.equals(actual), message);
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
    const Generator& zeroBase = zero;
    AreEqual(0, zero.generate(), "ZeroGenerator возвращает 0");
    AreEqual(0, zeroBase.generate(), "Виртуальный вызов Generator::generate");

    ConstantGenerator constant(-12);
    AreEqual(-12, constant.generate(), "ConstantGenerator возвращает заданное число");
    AreEqual(-12, constant.generate(), "ConstantGenerator повторяет число");

    RandomGenerator fixed(7, 7);
    AreEqual(7, fixed.generate(), "RandomGenerator: нижняя граница");
    AreEqual(7, fixed.generate(), "RandomGenerator: верхняя граница");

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
    AreEqual(10, stream.generate(), "IStreamGenerator: первое число");
    AreEqual(-25, stream.generate(), "IStreamGenerator: второе число");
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
    AreEqual(size_t(0), empty.rows(), "Конструктор Matrix() создаёт 0 строк");
    AreEqual(size_t(0), empty.columns(), "Конструктор Matrix() создаёт 0 столбцов");
    check(empty.toString().empty(), "Пустая матрица превращается в пустую строку");

    Matrix<int> alsoEmpty(0, 0);
    AreEqual(empty, alsoEmpty, "Сравнение двух пустых матриц");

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
    AreEqual(size_t(2), matrix.rows(), "Размерность по строкам");
    AreEqual(size_t(3), matrix.columns(), "Размерность по столбцам");
    AreEqual(7, matrix.at(0, 0), "Конструктор заполняет значением");
    AreEqual(7, matrix.at(1, 2), "Последний элемент заполнен");

    matrix[0][1] = 9;
    AreEqual(9, matrix.at(0, 1), "Изменение через operator[]");
    matrix.at(1, 2) = -2;
    AreEqual(-2, matrix[1][2], "Изменение через at и чтение через []");

    const Matrix<int>& constMatrix = matrix;
    AreEqual(9, constMatrix[0][1], "Константный operator[]");
    AreEqual(-2, constMatrix.at(1, 2), "Константный at");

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
    AreEqual(copy, matrix, "Копирующий конструктор");
    copy.at(0, 0) = 99;
    AreEqual(7, matrix.at(0, 0), "Копия не меняет оригинал");
    check(!copy.equals(matrix), "equals на разных элементах");

    Matrix<int> assigned;
    assigned = matrix;
    AreEqual(assigned, matrix, "Копирующее присваивание");

    Matrix<int> moved(move(copy));
    AreEqual(99, moved.at(0, 0), "Перемещающий конструктор");

    Matrix<int> movedAssigned;
    movedAssigned = move(moved);
    AreEqual(99, movedAssigned.at(0, 0), "Перемещающее присваивание");

    AreEqual(string("7 9 7\n7 7 -2"), matrix.toString(), "toString выводит все значения");
    ostringstream output;
    output << matrix;
    AreEqual(matrix.toString(), output.str(), "Оператор << выводит матрицу");

    Matrix<int> entered(2, 2, 5);
    istringstream numbers("1 2 3 4");
    numbers >> entered;
    AreEqual(makeMatrix({{1, 2}, {3, 4}}), entered, "Оператор >> читает матрицу");

    Matrix<int> unchanged(2, 2, 8);
    istringstream incomplete("1 2 3");
    incomplete >> unchanged;
    check(incomplete.fail(), "Оператор >> сообщает о неполном вводе");
    AreEqual(Matrix<int>(2, 2, 8), unchanged, "Ошибка >> не портит матрицу");

    ZeroGenerator zero;
    matrix.fill(zero);
    AreEqual(Matrix<int>(2, 3, 0), matrix, "Matrix::fill с ZeroGenerator");

    const Generator& constantBase = zero;
    Matrix<int> generated(2, 3, constantBase);
    AreEqual(Matrix<int>(2, 3, 0), generated,
             "Конструктор Matrix сразу заполняет через const Generator&");

    ConstantGenerator constant(4);
    matrix.fill(constant);
    AreEqual(Matrix<int>(2, 3, 4), matrix, "Matrix::fill с ConstantGenerator");

    Matrix<double> fractional(1, 2, 2.5);
    AreEqual(2.5, fractional.at(0, 1), "Matrix<double> — шаблонный класс");
    AreEqual(string("2.5 2.5"), fractional.toString(), "Matrix<double>::toString");
    istringstream doubleInput("3.5 -1.25");
    doubleInput >> fractional;
    AreEqual(3.5, fractional.at(0, 0), "Оператор >> для Matrix<double>");
    AreEqual(-1.25, fractional.at(0, 1), "Чтение второго double");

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
    AreEqual(makeMatrix({{2, -5, 1}, {7, 3, -9}, {4, -8, 6}}), task.getMatrix(),
             "Task1: пример варианта 5");

    Task1 tie(makeMatrix({{9, 9, -3}, {-5, -2, -4}}), generator);
    tie.solve();
    AreEqual(makeMatrix({{-9, 9, -3}, {-5, 2, -4}}), tie.getMatrix(),
             "Task1: повторяющиеся максимумы и отрицательные числа");

    Task1 single(makeMatrix({{0}}), generator);
    single.solve();
    AreEqual(0, single.getMatrix().at(0, 0), "Task1: нулевая матрица 1x1");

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
    AreEqual(INT_MIN, overflow.getMatrix().at(0, 0),
             "Task1: при исключении исходные данные сохранены");
}

/** @brief Проверить второе задание: добавление столбцов с нулями. */
void testTask2()
{
    ZeroGenerator generator;
    Task2 task(makeMatrix({{2, 5, 1}, {7, 3, 9}, {4, 8, 6}}), generator);
    task.solve();
    AreEqual(makeMatrix({{2, 5, 1, 0}, {7, 3, 9, 0}, {4, 8, 6, 0}}), task.getMatrix(),
             "Task2: пример варианта 5");

    Task2 ties(makeMatrix({{1, 9, 2}, {9, 4, 3}}), generator);
    ties.solve();
    AreEqual(makeMatrix({{1, 0, 9, 0, 2}, {9, 0, 4, 0, 3}}), ties.getMatrix(),
             "Task2: максимум в разных столбцах");

    Task2 sameColumn(makeMatrix({{9, 1}, {9, 2}}), generator);
    sameColumn.solve();
    AreEqual(makeMatrix({{9, 0, 1}, {9, 0, 2}}), sameColumn.getMatrix(),
             "Task2: максимум повторяется в одном столбце");

    Task2 negative(makeMatrix({{-3, -9}, {-1, -8}}), generator);
    negative.solve();
    AreEqual(makeMatrix({{-3, 0, -9}, {-1, 0, -8}}), negative.getMatrix(),
             "Task2: максимум может быть отрицательным");

    Task2 one(makeMatrix({{0}}), generator);
    one.solve();
    AreEqual(makeMatrix({{0, 0}}), one.getMatrix(), "Task2: матрица 1x1");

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
    AreEqual(Matrix<int>(2, 2, 3), exercise.getMatrix(),
             "Exercise::fill заполняет собственную матрицу");
    exercise.solve();
    AreEqual(makeMatrix({{-3, 3}, {-3, 3}}), exercise.getMatrix(),
             "Виртуальный вызов solve через Exercise&");

    Task2 second(makeMatrix({{1, 5}, {2, 3}}), generator);
    Exercise& secondBase = second;
    secondBase.solve();
    AreEqual(makeMatrix({{1, 5, 0}, {2, 3, 0}}), secondBase.getMatrix(),
             "Виртуальный вызов solve у второго наследника");

    istringstream input("1 2 3 4");
    IStreamGenerator keyboard(input);
    Matrix<int> original(2, 2, keyboard);
    Task1 independentFirst(original, keyboard);
    Task2 independentSecond(original, keyboard);
    independentFirst.solve();
    independentSecond.solve();
    AreEqual(makeMatrix({{1, 2}, {3, 4}}), original,
             "Обе задачи получают одну исходную матрицу без изменения копии");
    AreEqual(makeMatrix({{1, -2}, {3, -4}}), independentFirst.getMatrix(),
             "Task1 работает с копией исходной матрицы");
    AreEqual(makeMatrix({{1, 2, 0}, {3, 4, 0}}), independentSecond.getMatrix(),
             "Task2 работает с независимой копией исходной матрицы");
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
