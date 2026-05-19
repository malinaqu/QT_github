#include "binaryoperation.h"

#include <stdexcept>

BinaryOperation::BinaryOperation(Expression *left, char operation, Expression *right)
    : Expression(BINARY_OPERATION_TYPE)
{
    this->left = left;
    this->right = right;
    this->operation = operation;
}

BinaryOperation::~BinaryOperation()
{
    delete left;
    delete right;
}

double BinaryOperation::evaluate() const
{
    double leftValue = left->evaluate();
    double rightValue = right->evaluate();

    switch (operation)
    {
    case '+':
        return leftValue + rightValue;

    case '-':
        return leftValue - rightValue;

    case '*':
        return leftValue * rightValue;

    case '/':
        if (rightValue == 0)
            throw std::runtime_error("Division by zero");

        return leftValue / rightValue;

    default:
        throw std::runtime_error("Unknown operation");
    }
}
