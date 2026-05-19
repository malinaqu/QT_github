#ifndef TASK3_H
#define TASK3_H

#include <cstddef>
#include <cstdio>
#include <cstring>

template<typename Key, typename Value>
class Task3
{
private:
    // Узел стека
    struct StackNode {
        Key key;
        Value value;
        StackNode* next;
        StackNode(const Key& k, const Value& v) : key(k), value(v), next(nullptr) {}
    };

    // Структура стека
    struct Stack {
        StackNode* top;
        Stack() : top(nullptr) {}
    };

    // Массив стеков
    Stack* m_buckets;
    size_t m_size;
    size_t m_bucketCount;

    size_t hash(const Key& key) const {
        return static_cast<size_t>(key < 0 ? -key : key) % m_bucketCount;
    }

public:
    explicit Task3(size_t bucketCount = 16) : m_size(0), m_bucketCount(bucketCount) {
        m_buckets = new Stack[bucketCount];
    }

    ~Task3() {
        clear();
        delete[] m_buckets;
    }

    // Запрет копирования
    Task3(const Task3&) = delete;
    Task3& operator=(const Task3&) = delete;

    void insert(const Key& key, const Value& value) {
        size_t idx = hash(key);
        StackNode* current = m_buckets[idx].top;

        // Проверяем наличие ключа
        while (current) {
            if (current->key == key) {
                current->value = value;
                return;
            }
            current = current->next;
        }

        // Добавляем новый элемент
        StackNode* newNode = new StackNode(key, value);
        newNode->next = m_buckets[idx].top;
        m_buckets[idx].top = newNode;
        ++m_size;
    }

    bool remove(const Key& key) {
        size_t idx = hash(key);
        StackNode* current = m_buckets[idx].top;
        StackNode* prev = nullptr;

        while (current) {
            if (current->key == key) {
                if (prev)
                    prev->next = current->next;
                else
                    m_buckets[idx].top = current->next;

                delete current;
                --m_size;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }

    Value* find(const Key& key) {
        size_t idx = hash(key);
        StackNode* current = m_buckets[idx].top;

        while (current) {
            if (current->key == key)
                return &current->value;
            current = current->next;
        }
        return nullptr;
    }

    const Value* find(const Key& key) const {
        size_t idx = hash(key);
        StackNode* current = m_buckets[idx].top;

        while (current) {
            if (current->key == key)
                return &current->value;
            current = current->next;
        }
        return nullptr;
    }

    bool empty() const { return m_size == 0; }
    size_t size() const { return m_size; }
    size_t bucketCount() const { return m_bucketCount; }

    void clear() {
        for (size_t i = 0; i < m_bucketCount; ++i) {
            StackNode* current = m_buckets[i].top;
            while (current) {
                StackNode* next = current->next;
                delete current;
                current = next;
            }
            m_buckets[i].top = nullptr;
        }
        m_size = 0;
    }

    size_t countElementsAboveAverage() const {
        if (m_size == 0) return 0;

        long long sum = 0;
        size_t cnt = 0;

        for (size_t i = 0; i < m_bucketCount; ++i) {
            StackNode* current = m_buckets[i].top;
            while (current) {
                sum += current->key;
                ++cnt;
                current = current->next;
            }
        }

        double avg = static_cast<double>(sum) / cnt;
        size_t above = 0;

        for (size_t i = 0; i < m_bucketCount; ++i) {
            StackNode* current = m_buckets[i].top;
            while (current) {
                if (static_cast<double>(current->key) > avg)
                    ++above;
                current = current->next;
            }
        }

        return above;
    }

    template<typename Func>
    void forEach(Func func) const {
        for (size_t i = 0; i < m_bucketCount; ++i) {
            StackNode* current = m_buckets[i].top;
            while (current) {
                func(current->key, current->value);
                current = current->next;
            }
        }
    }

    // Вывод в Memo (возвращает строку с информацией о бакетах)
    char* printToMemo() const {
        size_t totalLen = 0;
        for (size_t i = 0; i < m_bucketCount; ++i) {
            char buf[256];
            snprintf(buf, 256, "Bucket %zu: ", i);
            totalLen += strlen(buf);

            StackNode* current = m_buckets[i].top;
            while (current) {
                snprintf(buf, 256, "[%d,%d] ", current->key, current->value);
                totalLen += strlen(buf);
                current = current->next;
            }
            totalLen += 2; // \n\0
        }

        char* result = new char[totalLen + 1];
        result[0] = '\0';

        for (size_t i = 0; i < m_bucketCount; ++i) {
            char buf[256];
            snprintf(buf, 256, "Bucket %zu: ", i);
            strcat(result, buf);

            StackNode* current = m_buckets[i].top;
            while (current) {
                snprintf(buf, 256, "[%d,%d] ", current->key, current->value);
                strcat(result, buf);
                current = current->next;
            }
            strcat(result, "\n");
        }

        return result;
    }
};

#endif // TASK3_H