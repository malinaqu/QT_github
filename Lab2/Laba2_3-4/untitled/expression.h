#ifndef EXPRESSION_H
#define EXPRESSION_H

enum ExpressionType
{
    NUMBER_TYPE,
    BINARY_OPERATION_TYPE
};

class Expression
{
private:
    ExpressionType typeCode;

protected:
    Expression(ExpressionType typeCode);

public:
    virtual ~Expression();

    virtual double evaluate() const = 0;

    friend bool check_equals(Expression const* left, Expression const* right);
};

#endif // EXPRESSION_H
