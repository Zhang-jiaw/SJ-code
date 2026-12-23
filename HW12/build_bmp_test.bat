@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d D:\SJ\HW12
echo === bmp_selfcheck ===
cl /nologo /W3 /EHsc /I. /Fe:test\bmp_selfcheck.exe test\bmp_selfcheck.cpp 12-b10-bmp.cpp 2>&1
echo === verify_transform ===
cl /nologo /W3 /EHsc /I. /Fe:test\verify_transform.exe test\verify_transform.cpp 12-b10-bmp.cpp 2>&1
echo === Done ===
