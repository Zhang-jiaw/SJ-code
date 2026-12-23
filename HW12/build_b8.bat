@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d D:\SJ\HW12
if not exist test12 mkdir test12
cl /nologo /W4 /EHsc /O2 /Fe:test12\12-b8-1.exe /Fo:test12\12-b8-1.obj 12-b8-1.cpp
echo CPP_EXIT=%ERRORLEVEL%
cl /nologo /W4 /O2 /Fe:test12\12-b8-2.exe /Fo:test12\12-b8-2.obj 12-b8-2.c
echo C_EXIT=%ERRORLEVEL%