@echo off
g++ -shared -DARRAYLIB_EXPORTS ArrayLib.cpp -Wl,--out-implib,libArrayLib.dll.a -o ArrayLib.dll || exit /b 1
g++ main.cpp -L. -lArrayLib -o Task3.exe || exit /b 1
echo Build successful. Run Task3.exe
