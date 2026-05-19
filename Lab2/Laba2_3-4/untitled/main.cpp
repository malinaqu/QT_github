#include <iostream>
#include <cmath>
#include <stdexcept>

#include "expression.h"
#include "number.h"
#include "binaryoperation.h"
#include "check_equals.h"

bool almostEqual(double a, double b)
{
    return std::fabs(a - b) < 0.000001;
}

void printTestResult(int number, const std::string &name, bool result)
{
    std::cout << "Test " << number << " - " << name << ": ";

    if (result)
        std::cout << "PASSED";
    else
        std::cout << "FAILED";

    std::cout << std::endl;
}

int main()
{
    int testNumber = 1;

    // Black-box test 1: Number
    {
        Expression *expr = new Number(10);
        printTestResult(testNumber++, "Number evaluate", almostEqual(expr->evaluate(), 10));
        delete expr;
    }

    // Black-box test 2: Addition
    {
        Expression *expr = new BinaryOperation(new Number(3), '+', new Number(7));
        printTestResult(testNumber++, "Addition", almostEqual(expr->evaluate(), 10));
        delete expr;
    }

    // Black-box test 3: Subtraction
    {
        Expression *expr = new BinaryOperation(new Number(10), '-', new Number(4));
        printTestResult(testNumber++, "Subtraction", almostEqual(expr->evaluate(), 6));
        delete expr;
    }

    // Black-box test 4: Multiplication
    {
        Expression *expr = new BinaryOperation(new Number(6), '*', new Number(5));
        printTestResult(testNumber++, "Multiplication", almostEqual(expr->evaluate(), 30));
        delete expr;
    }

    // Black-box test 5: Division
    {
        Expression *expr = new BinaryOperation(new Number(20), '/', new Number(4));
        printTestResult(testNumber++, "Division", almostEqual(expr->evaluate(), 5));
        delete expr;
    }

    // Black-box test 6: Complex expression 3 + 4.5 * 5 = 25.5
    {
        Expression *sube = new BinaryOperation(new Number(4.5), '*', new Number(5));
        Expression *expr = new BinaryOperation(new Number(3), '+', sube);

        printTestResult(testNumber++, "Complex expression", almostEqual(expr->evaluate(), 25.5));

        delete expr;
    }

    // Black-box test 7: Division by zero
    {
        bool exceptionThrown = false;

        try
        {
            Expression *expr = new BinaryOperation(new Number(10), '/', new Number(0));
            expr->evaluate();
            delete expr;
        }
        catch (const std::runtime_error &)
        {
            exceptionThrown = true;
        }

        printTestResult(testNumber++, "Division by zero", exceptionThrown);
    }

    // Black-box test 8: Unknown operation
    {
        bool exceptionThrown = false;

        try
        {
            Expression *expr = new BinaryOperation(new Number(10), '%', new Number(3));
            expr->evaluate();
            delete expr;
        }
        catch (const std::runtime_error &)
        {
            exceptionThrown = true;
        }

        printTestResult(testNumber++, "Unknown operation", exceptionThrown);
    }

    // Black-box test 9: check_equals Number and Number
    {
        Expression *left = new Number(1);
        Expression *right = new Number(2);

        printTestResult(testNumber++, "check_equals Number Number", check_equals(left, right) == true);

        delete left;
        delete right;
    }

    // Black-box test 10: check_equals Number and BinaryOperation
    {
        Expression *left = new Number(1);
        Expression *right = new BinaryOperation(new Number(2), '+', new Number(3));

        printTestResult(testNumber++, "check_equals Number BinaryOperation", check_equals(left, right) == false);

        delete left;
        delete right;
    }

    // Additional test 11: check_equals BinaryOperation and BinaryOperation
    {
        Expression *left = new BinaryOperation(new Number(1), '+', new Number(2));
        Expression *right = new BinaryOperation(new Number(3), '*', new Number(4));

        printTestResult(testNumber++, "check_equals BinaryOperation BinaryOperation", check_equals(left, right) == true);

        delete left;
        delete right;
    }

    std::cout << "Testing finished." << std::endl;

    return 0;
}
