#ifndef CHECK_HEADERS_H
#define CHECK_HEADERS_H

// Подключаем ВСЕ шаблоны
#include "task1.h"
#include "task2.h"
#include "task3.h"
#include "task4.h"
#include "task5.h"

// Проверяем, что типы видны
using Test1 = Task1<int>;
using Test2 = Task2<int, QString>;
using Test3 = Task3<int, int>;
using Test4 = Task4<int, QString>;
using Test5 = Task5<int>;

// Проверяем указатели
inline void test_pointers() {
    Test1* p1 = nullptr;
    Test2* p2 = nullptr;
    Test3* p3 = nullptr;
    Test4* p4 = nullptr;
    Test5* p5 = nullptr;
    (void)p1; (void)p2; (void)p3; (void)p4; (void)p5;
}

#endif