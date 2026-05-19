cmake_minimum_required(VERSION 3.16)

project(LABA7 VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
)

# ✅ Список всех task-файлов (отдельно для удобства)
set(TASK_FILES
    task1.h task1.cpp
    task2.h task2.cpp
    task3.h task3.cpp
    task4.h task4.cpp
    task5.h task5.cpp
    projecttask.h
    check_headers.h
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(LABA7
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        ${TASK_FILES}
    )
else()
    if(ANDROID)
        add_library(LABA7 SHARED
            ${PROJECT_SOURCES}
            ${TASK_FILES}  # ✅ Добавлено!
        )
    else()
        add_executable(LABA7
            ${PROJECT_SOURCES}
            ${TASK_FILES}  # ✅ Добавлено!
        )
    endif()
endif()

target_link_libraries(LABA7 PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.LABA7)
endif()

set_target_properties(LABA7 PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS LABA7
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(LABA7)
endif()