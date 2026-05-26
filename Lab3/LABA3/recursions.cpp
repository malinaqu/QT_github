#include "recursions.h"

#include <QDir>
#include <QFileInfoList>
#include <QtMath>
#include <stdexcept>

QString Recursions::intToBinary(long long number)
{
    if (number == 0)
    {
        return "";
    }

    return intToBinary(number / 2) + QString::number(number % 2);
}

QString Recursions::fractionToBinary(double fraction, int depth)
{
    if (depth <= 0 || fraction < 1e-10)
    {
        return "";
    }

    fraction *= 2.0;
    int bit = static_cast<int>(fraction);

    return QString::number(bit) + fractionToBinary(fraction - bit, depth - 1);
}

QString Recursions::decimalToBinary(double number, int fractionalDepth)
{
    if (fractionalDepth < 0)
    {
        throw std::invalid_argument("Глубина дробной части не может быть отрицательной");
    }

    QString result;

    if (number < 0)
    {
        result += "-";
        number = -number;
    }

    long long integerPart = static_cast<long long>(number);
    double fractionalPart = number - static_cast<double>(integerPart);

    if (integerPart == 0)
    {
        result += "0";
    }
    else
    {
        result += intToBinary(integerPart);
    }

    if (fractionalPart > 1e-10)
    {
        QString fraction = fractionToBinary(fractionalPart, fractionalDepth);

        if (!fraction.isEmpty())
        {
            result += "." + fraction;
        }
    }

    return result;
}

unsigned long long Recursions::ackermann(unsigned int m, unsigned int n)
{
    if (m > 4 || (m == 4 && n > 1))
    {
        throw std::overflow_error("Слишком большие значения для функции Аккермана");
    }

    if (m == 0)
    {
        return n + 1;
    }

    if (n == 0)
    {
        return ackermann(m - 1, 1);
    }

    return ackermann(m - 1, static_cast<unsigned int>(ackermann(m, n - 1)));
}

bool Recursions::hasZeroDigit(long long number)
{
    if (number < 0)
    {
        number = -number;
    }

    if (number == 0)
    {
        return true;
    }

    if (number < 10)
    {
        return false;
    }

    if (number % 10 == 0)
    {
        return true;
    }

    return hasZeroDigit(number / 10);
}

long long Recursions::countDigits(long long number)
{
    if (number < 10)
    {
        return 1;
    }

    return 1 + countDigits(number / 10);
}

long long Recursions::power10(long long power)
{
    if (power == 0)
    {
        return 1;
    }

    return 10 * power10(power - 1);
}

long long Recursions::reverseNumberInternal(long long number)
{
    if (number < 10)
    {
        return number;
    }

    long long digits = countDigits(number / 10);
    return (number % 10) * power10(digits) + reverseNumberInternal(number / 10);
}

long long Recursions::reverseNumber(long long number)
{
    if (number <= 0)
    {
        throw std::invalid_argument("Число должно быть натуральным");
    }

    if (hasZeroDigit(number))
    {
        throw std::invalid_argument("Число не должно содержать нулей");
    }

    return reverseNumberInternal(number);
}

void Recursions::hanoiInternal(int rings,
                               const QString &from,
                               const QString &to,
                               const QString &aux,
                               QStringList &steps)
{
    if (rings == 0)
    {
        return;
    }

    hanoiInternal(rings - 1, from, aux, to, steps);
    steps << QString("Переместить кольцо %1: %2 -> %3").arg(rings).arg(from).arg(to);
    hanoiInternal(rings - 1, aux, to, from, steps);
}

QStringList Recursions::hanoi(int rings)
{
    if (rings < 1)
    {
        throw std::invalid_argument("Количество колец должно быть больше нуля");
    }

    QStringList steps;
    hanoiInternal(rings, "A", "C", "B", steps);
    return steps;
}

int Recursions::hanoiMovesCount(int rings)
{
    if (rings < 1)
    {
        throw std::invalid_argument("Количество колец должно быть больше нуля");
    }

    if (rings == 1)
    {
        return 1;
    }

    return 2 * hanoiMovesCount(rings - 1) + 1;
}

FolderStats Recursions::countFolder(const QString &path)
{
    QDir dir(path);

    if (!dir.exists())
    {
        throw std::invalid_argument("Папка не существует");
    }

    FolderStats stats;

    QFileInfoList entries = dir.entryInfoList(QDir::AllEntries | QDir::NoDotAndDotDot,
                                              QDir::DirsFirst | QDir::Name);

    for (const QFileInfo &entry : entries)
    {
        if (entry.isDir())
        {
            stats.folders++;
            FolderStats inner = countFolder(entry.absoluteFilePath());
            stats.folders += inner.folders;
            stats.files += inner.files;
        }
        else if (entry.isFile())
        {
            stats.files++;
        }
    }

    return stats;
}
