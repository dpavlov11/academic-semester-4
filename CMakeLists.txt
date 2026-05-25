cmake_minimum_required(VERSION 3.14)
project(AcademicSemester4Tests LANGUAGES CXX)

# Настройка стандарта C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Для Windows: предотвращает конфликты с настройками компилятора MSVC
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

# Вместо скачивания из интернета, просто добавляем локальную папку
add_subdirectory(googletest)

# Включаем тестовое окружение CTest
enable_testing()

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

# Интегрируем тесты в систему тестирования
include(GoogleTest)
gtest_discover_tests(run_tests)