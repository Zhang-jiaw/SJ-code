@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d D:\SJ\HW12\test\b9
echo === test cpp ===
cl /nologo /W3 /EHsc /O2 /Fe:b9-1-test.exe b9-1-test.cpp 2>&1
echo === test c ===
cl /nologo /W3 /EHsc /O2 /Fe:b9-2-test.exe b9-2-test.c 2>&1
echo === Done ===
