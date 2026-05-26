#ifndef RECURSIONS_H
#define RECURSIONS_H

#include <QString>
#include <QStringList>

struct FolderStats
{
    int folders;
    int files;

    FolderStats(int foldersCount = 0, int filesCount = 0)
    {
        folders = foldersCount;
        files = filesCount;
    }
};

class Recursions
{
public:
    static QString decimalToBinary(double number, int fractionalDepth = 20);

    static unsigned long long ackermann(unsigned int m, unsigned int n);

    static bool hasZeroDigit(long long number);
    static long long reverseNumber(long long number);

    static QStringList hanoi(int rings);
    static int hanoiMovesCount(int rings);

    static FolderStats countFolder(const QString &path);

private:
    static QString intToBinary(long long number);
    static QString fractionToBinary(double fraction, int depth);

    static long long countDigits(long long number);
    static long long power10(long long power);
    static long long reverseNumberInternal(long long number);

    static void hanoiInternal(int rings,
                              const QString &from,
                              const QString &to,
                              const QString &aux,
                              QStringList &steps);
};

#endif // RECURSIONS_H
