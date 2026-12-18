# Benchmark — вариант 4: сравнение контейнеров

Сравниваются `std::vector`, `std::list` и `std::deque` на размерах 10³, 10⁴ и 10⁵:
вставка в начало/конец/середину, обход и удаление чётных элементов.
Для vector отдельно измеряется `push_back` с `reserve` и без него, включая число изменений capacity.

Реализованы также общие требования: RAII-таймер с меткой на `steady_clock`, граничные тесты,
проверка `std::is_sorted`, типы `int`, `double`, `std::string`, CTest и ненулевой код при провале.

## Сборка (рекомендуется Release)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/Benchmark
```

Быстрый запуск только для N=1000 и N=10000:

```bash
./build/Benchmark --quick
```

Windows / Visual Studio:
```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\Benchmark.exe --quick
```

## Интерпретация
`vector` обычно выигрывает при последовательном обходе благодаря непрерывному хранению и локальности кэша.
Вставка в начало/середину требует сдвига элементов. `list` имеет дешёвую вставку/удаление при уже
известном итераторе, но поиск позиции линейный и обход менее эффективен из-за разрозненных узлов.
`deque` поддерживает эффективную вставку на концах, но элементы не обязаны быть единым непрерывным блоком.
`reserve(N)` заранее выделяет память vector и обычно предотвращает повторные перераспределения.
