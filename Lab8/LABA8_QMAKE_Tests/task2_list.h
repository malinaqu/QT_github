#pragma once
#include <list>
#include <vector>
#include <functional>
#include <stdexcept>
#include <algorithm>

template<typename T, typename Compare = std::less<T>>
class BinaryHeapList {
private:
    std::list<T> data;
    Compare comp;

    void heapifyUp(size_t index) {
        while (index > 0) {
            size_t parent = (index - 1) / 2;
            auto parentIt = std::next(data.begin(), parent);
            auto currentIt = std::next(data.begin(), index);

            if (comp(*parentIt, *currentIt)) {
                std::iter_swap(parentIt, currentIt);
                index = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(size_t index) {
        size_t size = data.size();
        while (true) {
            size_t extremum = index;
            size_t left = 2 * index + 1;
            size_t right = 2 * index + 2;

            if (left < size) {
                auto extIt = std::next(data.begin(), extremum);
                auto leftIt = std::next(data.begin(), left);
                if (comp(*extIt, *leftIt))
                    extremum = left;
            }
            if (right < size) {
                auto extIt = std::next(data.begin(), extremum);
                auto rightIt = std::next(data.begin(), right);
                if (comp(*extIt, *rightIt))
                    extremum = right;
            }

            if (extremum == index) break;

            auto extIt = std::next(data.begin(), index);
            auto swapIt = std::next(data.begin(), extremum);
            std::iter_swap(extIt, swapIt);
            index = extremum;
        }
    }

public:
    explicit BinaryHeapList(Compare cmp = Compare()) : comp(cmp) {}

    void push(const T& value) {
        data.push_back(value);
        heapifyUp(data.size() - 1);
    }

    void pop() {
        if (empty()) throw std::underflow_error("Heap is empty");
        data.front() = data.back();
        data.pop_back();
        if (!empty()) heapifyDown(0);
    }

    const T& top() const {
        if (empty()) throw std::underflow_error("Heap is empty");
        return data.front();
    }

    bool empty() const { return data.empty(); }
    size_t size() const { return data.size(); }
    void clear() { data.clear(); }

    bool contains(const T& value) const {
        return std::find(data.begin(), data.end(), value) != data.end();
    }

    std::vector<T> toArray() const {
        return std::vector<T>(data.begin(), data.end());
    }
};