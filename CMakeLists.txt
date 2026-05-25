cmake_minimum_required(VERSION 3.14)
project(AcademicSemester4Tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Подключение Google Test через FetchContent
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/0c4bcb639ce1e4a07ef9b13fec1910da52b57e79.zip
)
# For Windows: prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Указываем, где искать заголовочные файлы
include_directories(include)

# Создаем тестовый исполняемый файл
add_executable(run_tests
    tests/test_structures.cpp
)

# Связываем тесты с gtest и gtest_main (автоматический main)
target_link_libraries(run_tests
    gtest
    gtest_main
)

# Регистрируем тест в CTest
include(GoogleTest)
gtest_discover_tests(run_tests)
