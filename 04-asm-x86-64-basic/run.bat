@echo off
g++ -std=c++17 -Wall -Wextra main.cpp operations.S -o basic_x86_64.exe
if errorlevel 1 exit /b 1
basic_x86_64.exe