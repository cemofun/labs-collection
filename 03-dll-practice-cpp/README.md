# DLL на C++ — практическая работа

Проекты Task1–Task5 соответствуют пяти задачам методички. Каждый проект собирается отдельно MinGW-w64/G++ в Windows. В Task1–Task3 клиент связывается с DLL при сборке через import library; Task4 и Task5 загружают DLL во время выполнения через Windows API.

## Как открыть

В VS Code: Файл → Открыть папку → `03-dll-practice-cpp`.
Для сборки открой нужную папку Task1, Task2, … Task5 в терминале VS Code и выполни `build.bat`. DLL и EXE появятся в этой же папке. Затем запусти соответствующий exe.

Для каждой задачи в её каталоге есть свой `build.bat` с командами сборки. Нужен MinGW-w64 с `g++` в PATH. Task4/Task5 используют `windows.h`, поэтому собираются для Windows.

Task1: `cd Task1; .\build.bat; .\Task1.exe`
Task2: `cd Task2; .\build.bat; .\Task2.exe`
Task3: `cd Task3; .\build.bat; .\Task3.exe`
Task4: `cd Task4; .\build.bat; .\Task4.exe`
Task5: `cd Task5; .\build.bat; .\Task5.exe`

Сначала проверь `g++ --version`. Если `g++` не распознаётся, настрой MinGW-w64 и перезапусти VS Code.
