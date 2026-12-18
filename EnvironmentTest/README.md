# EnvironmentTest — вариант 4

Проект выводит версию `1.2.3`, генерируемую из `src/Version.h.in` посредством `configure_file`.
Опция `ENABLE_VERBOSE` включает диагностику компилятора, стандарта C++ и разрядности.

```bash
cmake -S . -B build
cmake --build build
./build/EnvironmentTest

cmake -S . -B build -DENABLE_VERBOSE=ON
cmake --build build
./build/EnvironmentTest
```

Windows: для Visual Studio исполняемый файл обычно находится в `build/Debug/EnvironmentTest.exe`
или `build/Release/EnvironmentTest.exe`; для одноконфигурационных генераторов — непосредственно в `build`.
