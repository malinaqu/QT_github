#include "check_equals.h"

bool check_equals(Expression const* left, Expression const* right)
{
    if (left == nullptr || right == nullptr)
        return false;

    return left->typeCode == right->typeCode;
}
