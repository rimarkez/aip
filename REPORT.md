# Что приложить к отчёту

Фактические значения времени и конфигурационные логи зависят от компьютера, поэтому их нужно
получить запуском команд из README соответствующей работы. Не используйте придуманные результаты.

## EnvironmentTest
- конфигурация CMake без `ENABLE_VERBOSE` и с `-DENABLE_VERBOSE=ON`;
- сборка и вывод запуска обоих вариантов;
- `git status --ignored` или `git check-ignore EnvironmentTest/build`.

## BasicUT
- вывод `BasicUT` для нескольких `--in` и `--ct`;
- вывод `BasicUTRunner`;
- `ctest --test-dir build --output-on-failure`;
- пример обработки отрицательного значения, NaN, infinity и неподдерживаемого типа.

## Benchmark
- вывод `BenchmarkUTRunner` в Debug и Release;
- `ctest --test-dir build --output-on-failure`;
- таблицы замеров для трёх размеров и трёх контейнеров;
- сравнение reserve/no-reserve и объяснение влияния локальности данных.
