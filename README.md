# aip — лабораторные работы по C++ и CMake

Репозиторий содержит три самостоятельных CMake-проекта. Общего `CMakeLists.txt` в корне нет.

| Работа | Реализованный вариант |
|---|---|
| EnvironmentTest | Вариант 4 — конфигурирование CMake |
| BasicUT | Вариант 4 — обратные преобразования и обработка ошибок |
| Benchmark | Вариант 4 — сравнение контейнеров |

## Требования
- CMake 3.16+
- Компилятор C++17 (GCC, Clang или MSVC)
- Git

## Сборка
Открывайте в VS Code папку конкретной работы, а не корень `aip`.

Из папки нужного проекта:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Для Benchmark используйте Release, поскольку это работа по измерению производительности:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

Для Windows с Visual Studio:
```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

## GitHub
Создайте пустой репозиторий `aip`, затем из этой папки выполните:

```bash
git init
git add .
git commit -m "Add EnvironmentTest, BasicUT and Benchmark labs"
git branch -M main
git remote add origin https://github.com/<YOUR-USERNAME>/aip.git
git push -u origin main
```

Каталоги сборки игнорируются общим `.gitignore`.
