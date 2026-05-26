#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <QVector>
#include <QStringList>

namespace Algorithms
{
    void heapSort(QVector<int> &arr);
    void quickSort(QVector<int> &arr);
    void mergeSort(QVector<int> &arr);

    int binsearch(const QVector<int> &arr, int digit);

    void interpolationSort(QVector<int> &arr, QStringList &steps);
    long long binpow(long long digit, long long power, long long mod);

    QVector<double> mediansOfTriples(const QVector<int> &arr);

    QString vectorToString(const QVector<int> &arr);
    QString vectorToString(const QVector<double> &arr);
}

#endif // ALGORITHMS_H
