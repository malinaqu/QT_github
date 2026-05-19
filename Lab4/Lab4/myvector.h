#ifndef MYVECTOR_H
#define MYVECTOR_H

#include <stdexcept>
#include <cstddef>

template <typename T>
class MyVectorIterator
{
private:
    T *ptr;

public:
    MyVectorIterator(T *p = nullptr)
        : ptr(p)
    {
    }

    T &operator*() const
    {
        return *ptr;
    }

    T *operator->() const
    {
        return ptr;
    }

    MyVectorIterator &operator++()
    {
        ++ptr;
        return *this;
    }

    MyVectorIterator operator++(int)
    {
        MyVectorIterator temp = *this;
        ++ptr;
        return temp;
    }

    MyVectorIterator &operator--()
    {
        --ptr;
        return *this;
    }

    MyVectorIterator operator--(int)
    {
        MyVectorIterator temp = *this;
        --ptr;
        return temp;
    }

    MyVectorIterator operator+(int n) const
    {
        return MyVectorIterator(ptr + n);
    }

    MyVectorIterator operator-(int n) const
    {
        return MyVectorIterator(ptr - n);
    }

    int operator-(const MyVectorIterator &other) const
    {
        return static_cast<int>(ptr - other.ptr);
    }

    bool operator==(const MyVectorIterator &other) const
    {
        return ptr == other.ptr;
    }

    bool operator!=(const MyVectorIterator &other) const
    {
        return ptr != other.ptr;
    }

    bool operator<(const MyVectorIterator &other) const
    {
        return ptr < other.ptr;
    }

    T *raw() const
    {
        return ptr;
    }
};

template <typename T>
class MyVector
{
public:
    typedef MyVectorIterator<T> iterator;
    typedef MyVectorIterator<const T> const_iterator;
    typedef MyVectorIterator<T> reverse_iterator;

private:
    T *items;
    int count;
    int reserved;

    void reallocate(int newCapacity)
    {
        if (newCapacity < count)
            newCapacity = count;

        T *newItems = nullptr;

        if (newCapacity > 0)
            newItems = new T[newCapacity];

        for (int i = 0; i < count; ++i)
            newItems[i] = items[i];

        delete[] items;
        items = newItems;
        reserved = newCapacity;
    }

public:
    MyVector()
        : items(nullptr), count(0), reserved(0)
    {
    }

    explicit MyVector(int size)
        : items(nullptr), count(0), reserved(0)
    {
        resize(size);
    }

    MyVector(const MyVector &other)
        : items(nullptr), count(0), reserved(0)
    {
        assign(other.begin(), other.end());
    }

    ~MyVector()
    {
        delete[] items;
    }

    MyVector &operator=(const MyVector &other)
    {
        if (this != &other)
            assign(other.begin(), other.end());

        return *this;
    }

    T &operator[](int index)
    {
        return items[index];
    }

    const T &operator[](int index) const
    {
        return items[index];
    }

    void assign(int n, const T &value)
    {
        clear();
        reserve(n);

        for (int i = 0; i < n; ++i)
            push_back(value);
    }

    void assign(const_iterator first, const_iterator last)
    {
        clear();
        int n = last - first;
        reserve(n);

        for (const_iterator it = first; it != last; ++it)
            push_back(*it);
    }

    T &at(int index)
    {
        if (index < 0 || index >= count)
            throw std::out_of_range("Index is out of range");

        return items[index];
    }

    const T &at(int index) const
    {
        if (index < 0 || index >= count)
            throw std::out_of_range("Index is out of range");

        return items[index];
    }

    T &back()
    {
        if (empty())
            throw std::out_of_range("Vector is empty");

        return items[count - 1];
    }

    T &front()
    {
        if (empty())
            throw std::out_of_range("Vector is empty");

        return items[0];
    }

    iterator begin()
    {
        return iterator(items);
    }

    const_iterator begin() const
    {
        return const_iterator(items);
    }

    const_iterator cbegin() const
    {
        return const_iterator(items);
    }

    iterator end()
    {
        return iterator(items + count);
    }

    const_iterator end() const
    {
        return const_iterator(items + count);
    }

    reverse_iterator rbegin()
    {
        if (empty())
            return reverse_iterator(items);

        return reverse_iterator(items + count - 1);
    }

    reverse_iterator rend()
    {
        return reverse_iterator(items - 1);
    }

    int capacity() const
    {
        return reserved;
    }

    void clear()
    {
        count = 0;
    }

    T *data()
    {
        return items;
    }

    const T *data() const
    {
        return items;
    }

    template <typename... Args>
    iterator emplace(iterator position, Args... args)
    {
        int index = position - begin();
        insert(position, T(args...));
        return begin() + index;
    }

    template <typename... Args>
    void emplace_back(Args... args)
    {
        push_back(T(args...));
    }

    bool empty() const
    {
        return count == 0;
    }

    iterator erase(iterator position)
    {
        int index = position - begin();

        if (index < 0 || index >= count)
            throw std::out_of_range("Erase position is invalid");

        for (int i = index; i < count - 1; ++i)
            items[i] = items[i + 1];

        --count;
        return begin() + index;
    }

    iterator erase(iterator first, iterator last)
    {
        int firstIndex = first - begin();
        int lastIndex = last - begin();

        if (firstIndex < 0 || lastIndex > count || firstIndex > lastIndex)
            throw std::out_of_range("Erase range is invalid");

        int removed = lastIndex - firstIndex;

        for (int i = firstIndex; i + removed < count; ++i)
            items[i] = items[i + removed];

        count -= removed;
        return begin() + firstIndex;
    }

    iterator insert(iterator position, const T &value)
    {
        int index = position - begin();

        if (index < 0 || index > count)
            throw std::out_of_range("Insert position is invalid");

        if (count == reserved)
            reserve(reserved == 0 ? 1 : reserved * 2);

        for (int i = count; i > index; --i)
            items[i] = items[i - 1];

        items[index] = value;
        ++count;

        return begin() + index;
    }

    void insert(iterator position, int n, const T &value)
    {
        for (int i = 0; i < n; ++i)
        {
            position = insert(position, value);
            ++position;
        }
    }

    int max_size() const
    {
        return 2147483647 / static_cast<int>(sizeof(T));
    }

    void pop_back()
    {
        if (empty())
            throw std::out_of_range("Vector is empty");

        --count;
    }

    void push_back(const T &value)
    {
        if (count == reserved)
            reserve(reserved == 0 ? 1 : reserved * 2);

        items[count] = value;
        ++count;
    }

    void reserve(int newCapacity)
    {
        if (newCapacity > reserved)
            reallocate(newCapacity);
    }

    void resize(int newSize)
    {
        if (newSize < 0)
            throw std::invalid_argument("New size cannot be negative");

        if (newSize > reserved)
            reserve(newSize);

        for (int i = count; i < newSize; ++i)
            items[i] = T();

        count = newSize;
    }

    int size() const
    {
        return count;
    }

    void swap(MyVector &other)
    {
        T *tempItems = items;
        items = other.items;
        other.items = tempItems;

        int tempCount = count;
        count = other.count;
        other.count = tempCount;

        int tempReserved = reserved;
        reserved = other.reserved;
        other.reserved = tempReserved;
    }
};

#endif // MYVECTOR_H
