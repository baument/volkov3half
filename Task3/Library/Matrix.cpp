#include "Matrix.h"

using namespace std;

namespace miit::algebra
{
// Дополнительная явная инстанциация двух типов для сборки Library.
// Полные определения шаблонов видны в Matrix.h, поэтому работают и другие числовые типы.
template class Matrix<int>;
template class Matrix<double>;
}
