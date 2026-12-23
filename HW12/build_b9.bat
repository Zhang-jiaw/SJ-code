@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d D:\SJ\HW12
if not exist test\b9 mkdir test\b9
echo === MSVC 12-b9-1.cpp ===
cl /nologo /W3 /EHsc /O2 /Fe:test\b9\12-b9-1.exe 12-b9-1.cpp 2>&1
echo === MSVC 12-b9-2.c ===
cl /nologo /W3 /EHsc /O2 /Fe:test\b9\12-b9-2.exe 12-b9-2.c 2>&1
echo === GCC 12-b9-1.cpp ===
set PATH=C:\WinLibs\mingw64\bin;%PATH%
g++ -std=c++14 -Wall -Wextra -O2 -o test\b9\12-b9-1_gcc.exe 12-b9-1.cpp 2>&1
echo === GCC 12-b9-2.c ===
gcc -std=c11 -Wall -Wextra -O2 -o test\b9\12-b9-2_gcc.exe 12-b9-2.c 2>&1
echo === Done ===
