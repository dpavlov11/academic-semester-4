cmake_minimum_required(VERSION 3.14)
project(Semestr_4 LANGUAGES CXX)

# Устанавливаем стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Автоматическое скачивание фреймворка Google Test из официального репозитория
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com
)
# Форсируем сборку gtest в виде статических библиотек
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Создаем исполняемый файл из вашего кода
add_executable(run_tests main.cpp)

# Связываем исполняемый файл с библиотеками Google Test
target_link_libraries(run_tests gtest_main)

# Включаем возможность обнаружения тестов (для IDE)
include(GoogleTest)
gtest_discover_tests(run_tests)
