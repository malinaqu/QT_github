Лабораторная работа 8 — qmake + отдельная библиотека

Структура:
1) LABA8_LIB — отдельный проект статической библиотеки lib.
   Внутри находятся собственные шаблонные контейнеры:
   - task1.h / task1_impl.h — BinarySearchTree
   - task2_array.h — BinaryHeapArray
   - task2_list.h — BinaryHeapList
   - task3.h — Map, Set, UnorderedMap

2) LABA8_QMAKE — основное Qt Widgets-приложение.
   Подключает библиотеку через INCLUDEPATH и LIBS.

3) LABA8_QMAKE_Tests — отдельный проект Qt Test.
   Тестирует контейнеры из библиотеки LABA8_LIB.

Как открыть:
- Лучше открыть LABA8_ALL.pro, тогда Qt Creator увидит сразу библиотеку, приложение и тесты.
- Сначала собирается LABA8_LIB, затем приложение и тесты.
