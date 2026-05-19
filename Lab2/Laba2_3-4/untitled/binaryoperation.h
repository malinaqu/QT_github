#ifndef BINARYOPERATION_H
#define BINARYOPERATION_H

#include "expression.h"

class BinaryOperation : public Expression
{
private:
    Expression *left;
    Expression *right;
    char operation;

public:
    BinaryOperation(Expression *left, char operation, Expression *right);
    ~BinaryOperation();

    double evaluate() const override;
};

#endif // BINARYOPERATION_H
