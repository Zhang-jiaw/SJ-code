@echo off
set PATH=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.51.36231\bin\Hostx64\x64;%PATH%
set INCLUDE=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.51.36231\include;C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.51.36231\ATLMFC\include;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\ucrt;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\um;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\shared;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\winrt
set LIB=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.51.36231\lib\x64;C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\ucrt\x64;C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\um\x64
cd /d D:\SJ\HW12
echo === MSVC /W4 Compiling 12-b6.c ===
cl /nologo /W4 /O2 /Fe:test\12-b6_w4.exe 12-b6.c 2>&1
echo EXIT CODE: %ERRORLEVEL%
echo === MSVC /W4 Compiling 12-b7.c ===
cl /nologo /W4 /O2 /Fe:test\12-b7_w4.exe 12-b7.c 2>&1
echo EXIT CODE: %ERRORLEVEL%