# Academic Semester 4 — Юнит-тесты на Google Test (gtest)

Репозиторий содержит реализацию интерфейсов структуры данных и соответствующих юнит-тестов с использованием фреймворка **Google Test**.

## 📂 Структура проекта

```text
academic-semester-4/
├── CMakeLists.txt             # Сценарий сборки CMake
├── README.md                  # Документация проекта
├── include/                   # Папка для заголовочных файлов
│   └── structures.h           # Интерфейсы классов (Queue, Heap, BinaryTree)
└── tests/                     # Папка для юнит-тестов
    └── test_structures.cpp    # Тесты gtest для проверки интерфейсов
```

## 🛠️ Требования для сборки

Для сборки и запуска проекта вам понадобятся:
- Компилятор с поддержкой **C++17** (GCC, Clang или MSVC)
- **CMake** версии 3.14 или выше
- Подключение к интернету (Google Test скачивается автоматически через CMake FetchContent)

## 🚀 Сборка и запуск тестов

Выполните следующие команды в терминале из корневой директории проекта:

### 1. Генерация файлов сборки
```bash
cmake -S . -B build
```

### 2. Сборка проекта
```bash
cmake --build build
```

### 3. Запуск тестов
```bash
cd build && ctest --output-on-failure
```
Или напрямую запустите исполняемый файл:
```bash
./build/run_tests  # Для Linux/macOS
.\build\Debug\run_tests.exe  # Для Windows (MSVC)
```
