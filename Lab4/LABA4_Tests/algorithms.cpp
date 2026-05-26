#include "algorithms.h"

#include <algorithm>

namespace
{
    void heapify(QVector<int> &arr, int n, int i)
    {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && arr[left] > arr[largest])
            largest = left;

        if (right < n && arr[right] > arr[largest])
            largest = right;

        if (largest != i)
        {
            int temp = arr[i];
            arr[i] = arr[largest];
            arr[largest] = temp;
            heapify(arr, n, largest);
        }
    }

    int partition(QVector<int> &arr, int low, int high)
    {
        int pivot = arr[high];
        int i = low - 1;

        for (int j = low; j < high; ++j)
        {
            if (arr[j] <= pivot)
            {
                ++i;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }

        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;

        return i + 1;
    }

    void quickSortRecursive(QVector<int> &arr, int low, int high)
    {
        if (low < high)
        {
            int pi = partition(arr, low, high);
            quickSortRecursive(arr, low, pi - 1);
            quickSortRecursive(arr, pi + 1, high);
        }
    }

    void merge(QVector<int> &arr, int left, int mid, int right)
    {
        int n1 = mid - left + 1;
        int n2 = right - mid;

        QVector<int> L(n1);
        QVector<int> R(n2);

        for (int i = 0; i < n1; ++i)
            L[i] = arr[left + i];

        for (int j = 0; j < n2; ++j)
            R[j] = arr[mid + 1 + j];

        int i = 0;
        int j = 0;
        int k = left;

        while (i < n1 && j < n2)
        {
            if (L[i] <= R[j])
            {
                arr[k] = L[i];
                ++i;
            }
            else
            {
                arr[k] = R[j];
                ++j;
            }
            ++k;
        }

        while (i < n1)
        {
            arr[k] = L[i];
            ++i;
            ++k;
        }

        while (j < n2)
        {
            arr[k] = R[j];
            ++j;
            ++k;
        }
    }

    void mergeSortRecursive(QVector<int> &arr, int left, int right)
    {
        if (left < right)
        {
            int mid = left + (right - left) / 2;
            mergeSortRecursive(arr, left, mid);
            mergeSortRecursive(arr, mid + 1, right);
            merge(arr, left, mid, right);
        }
    }

    QString currentStep(const QVector<int> &arr)
    {
        return Algorithms::vectorToString(arr);
    }
}

void Algorithms::heapSort(QVector<int> &arr)
{
    int n = arr.size();

    for (int i = n / 2 - 1; i >= 0; --i)
        heapify(arr, n, i);

    for (int i = n - 1; i > 0; --i)
    {
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        heapify(arr, i, 0);
    }
}

void Algorithms::quickSort(QVector<int> &arr)
{
    if (!arr.isEmpty())
        quickSortRecursive(arr, 0, arr.size() - 1);
}

void Algorithms::mergeSort(QVector<int> &arr)
{
    if (!arr.isEmpty())
        mergeSortRecursive(arr, 0, arr.size() - 1);
}

int Algorithms::binsearch(const QVector<int> &arr, int digit)
{
    int left = 0;
    int right = arr.size() - 1;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;

        if (arr[mid] == digit)
            return mid;

        if (arr[mid] < digit)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}

void Algorithms::interpolationSort(QVector<int> &arr, QStringList &steps)
{
    steps.clear();

    if (arr.isEmpty())
        return;

    steps << "Начальный массив: " + currentStep(arr);

    for (int i = 1; i < arr.size(); ++i)
    {
        int key = arr[i];
        int left = 0;
        int right = i - 1;
        int position = 0;

        while (left <= right && arr[left] != arr[right])
        {
            long long numerator = static_cast<long long>(key - arr[left]) * (right - left);
            long long denominator = arr[right] - arr[left];
            position = left + static_cast<int>(numerator / denominator);

            if (position < left)
                position = left;
            if (position > right)
                position = right;

            if (arr[position] < key)
                left = position + 1;
            else
                right = position - 1;
        }

        if (left <= right && arr[left] < key)
            position = left + 1;
        else
            position = left;

        for (int j = i; j > position; --j)
            arr[j] = arr[j - 1];

        arr[position] = key;

        steps << QString("Шаг %1: %2").arg(i).arg(currentStep(arr));
    }
}

long long Algorithms::binpow(long long digit, long long power, long long mod)
{
    if (mod == 1)
        return 0;

    long long result = 1 % mod;
    digit %= mod;

    while (power > 0)
    {
        if (power & 1)
            result = (result * digit) % mod;

        digit = (digit * digit) % mod;
        power >>= 1;
    }

    return result;
}

QVector<double> Algorithms::mediansOfTriples(const QVector<int> &arr)
{
    QVector<double> result;

    for (int i = 0; i < arr.size(); i += 3)
    {
        int count = qMin(3, arr.size() - i);

        if (count == 3)
        {
            int a = arr[i];
            int b = arr[i + 1];
            int c = arr[i + 2];

            if (a > b) { int t = a; a = b; b = t; }
            if (b > c) { int t = b; b = c; c = t; }
            if (a > b) { int t = a; a = b; b = t; }

            result.append(b);
        }
        else
        {
            double sum = 0;
            for (int j = 0; j < count; ++j)
                sum += arr[i + j];

            result.append(sum / count);
        }
    }

    return result;
}

QString Algorithms::vectorToString(const QVector<int> &arr)
{
    QStringList parts;

    for (int value : arr)
        parts << QString::number(value);

    return "{" + parts.join(", ") + "}";
}

QString Algorithms::vectorToString(const QVector<double> &arr)
{
    QStringList parts;

    for (double value : arr)
        parts << QString::number(value, 'g', 10);

    return "{" + parts.join(", ") + "}";
}
