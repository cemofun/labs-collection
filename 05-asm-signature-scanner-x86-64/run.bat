@echo off
if "%~1"=="" (
  echo Usage: run.bat ^<file^|directory^>
  exit /b 1
)
g++ -std=c++17 -Wall -Wextra main.cpp scanner.S -o sigscan.exe
if errorlevel 1 exit /b 1
sigscan.exe %*