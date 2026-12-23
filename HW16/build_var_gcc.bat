@echo off
set PATH=C:\WinLibs\mingw64\bin;%PATH%
cd /d D:\SJ\HW16\test\var
for %%f in (*.cpp) do (
  g++ -std=c++14 -Wall -o %%~nf_gcc.exe %%f > %%~nf_gcc.log 2>&1
  echo %%~nf EXIT=%ERRORLEVEL%
)
