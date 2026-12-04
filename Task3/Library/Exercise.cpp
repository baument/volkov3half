#include "Exercise.h"
#include <utility>

using namespace std;

namespace miit::algebra
{
Exercise::Exercise(Matrix<int> matrix, const Generator& generator)
    : matrix_(move(matrix)), generator_(generator)
{
}

Exercise::~Exercise() = default;

void Exercise::fill()
{
    matrix_.fill(generator_);
}

const Matrix<int>& Exercise::getMatrix() const
{
    return matrix_;
}
}
