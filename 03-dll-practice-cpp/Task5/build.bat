@echo off
g++ -shared -DSTATISTICS_EXPORTS Statistics.cpp -o Statistics.dll || exit /b 1
g++ main.cpp -o Task5.exe || exit /b 1
echo Build successful. Run Task5.exe