#pragma once

#include "Generator.h"

namespace miit::algebra
{
using namespace std;

/** @brief Генератор, который всегда возвращает ноль. */
class ZeroGenerator : public Generator
{
public:
    /**
     * @brief Получить нулевой элемент.
     * @return Всегда 0.
     */
    int generate() const override;
};
}
