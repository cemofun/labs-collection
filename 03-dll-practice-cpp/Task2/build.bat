@echo off
g++ -shared -DMATHLIB_EXPORTS MathLib.cpp -Wl,--out-implib,libMathLib.dll.a -o MathLib.dll || exit /b 1
g++ main.cpp -L. -lMathLib -o Task2.exe || exit /b 1
echo Build successful. Run Task2.exe
