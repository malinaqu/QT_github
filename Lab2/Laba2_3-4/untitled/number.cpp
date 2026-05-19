#include "number.h"

Number::Number(double value)
    : Expression(NUMBER_TYPE)
{
    this->value = value;
}

double Number::evaluate() const
{
    return value;
}
