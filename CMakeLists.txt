cmake_minimum_required(VERSION 3.14)
project(AcademicSemester4Tests LANGUAGES CXX)

# Настройка стандарта C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Для Windows: предотвращает конфликты с настройками компилятора MSVC
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

# Принудительно выводим исполняемые файлы прямо в папку build (без подпапок Debug/Release)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR})

# Добавляем локальную папку googletest
add_subdirectory(googletest)

# Указываем компилятору, где искать заголовочные файлы (интерфейсы)
include_directories(include)

# Создаем тестовый исполняемый файл
add_executable(run_tests
    tests/test_structures.cpp
)

# Связываем исполняемый файл с библиотеками gtest
target_link_libraries(run_tests
    gtest
    gtest_main
)