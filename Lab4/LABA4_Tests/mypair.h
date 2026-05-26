#ifndef MYPAIR_H
#define MYPAIR_H

template <typename T1, typename T2>
class MyPair
{
public:
    T1 first;
    T2 second;

    MyPair()
        : first(), second()
    {
    }

    MyPair(const T1 &firstValue, const T2 &secondValue)
        : first(firstValue), second(secondValue)
    {
    }
};

#endif // MYPAIR_H
