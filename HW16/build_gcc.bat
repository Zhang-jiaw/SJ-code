@echo off
set PATH=C:\WinLibs\mingw64\bin;%PATH%
cd /d D:\SJ\HW16
if not exist test mkdir test
for %%f in (16-b1-*.cpp) do (
  echo ===== %%f =====
  g++ -std=c++14 -Wall -Wextra -o test\%%~nf_gcc.exe %%f 2>&1
  echo EXITCODE=%ERRORLEVEL%
)
