@echo off
g++ -shared -DGEOMETRY_EXPORTS Geometry.cpp -o Geometry.dll || exit /b 1
g++ main.cpp -o Task4.exe || exit /b 1
echo Build successful. Run Task4.exe