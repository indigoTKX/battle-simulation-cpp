# Battle Test

Пошаговая симуляция боя мечников и охотников на клеточной карте.
Программа принимает путь к файлу сценария и выводит события в stdout.

## Сборка и запуск

Нужны CMake 3.27+ и компилятор с поддержкой C++20.
Пример для Windows и Visual Studio 2022 из корня проекта.

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
.\build\Release\sw_battle_test.exe commands_example.txt
```

Для проверки движения и боя можно передать `test_diagonal_march.txt`,
`test_melee.txt` или `test_ranged.txt`.
