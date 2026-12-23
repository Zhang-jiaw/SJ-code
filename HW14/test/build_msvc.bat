@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
set "INCLUDE=%INCLUDE%;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\ucrt;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\shared;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\um;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\winrt;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\cppwinrt"
set "LIB=%LIB%;C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\ucrt\x64;C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\um\x64"
cd /d "D:\SJ\HW14\test\msvc"
cl /nologo /W4 /EHsc /std:c++17 "D:\SJ\HW14\14-b1.cpp" /Fe:14-b1.exe /Fo:14-b1.obj
cl /nologo /W4 /EHsc /std:c++17 "D:\SJ\HW14\14-b2.cpp" /Fe:14-b2.exe /Fo:14-b2.obj
cl /nologo /W4 /EHsc /std:c++17 "D:\SJ\HW14\14-b3.cpp" /Fe:14-b3.exe /Fo:14-b3.obj
cl /nologo /W4 /EHsc /std:c++17 "D:\SJ\HW14\14-b4.cpp" /Fe:14-b4.exe /Fo:14-b4.obj
cl /nologo /W4 /std:c11 "D:\SJ\HW14\14-b5-1.c" /Fe:14-b5-1.exe /Fo:14-b5-1.obj
cl /nologo /W4 /EHsc /std:c++17 "D:\SJ\HW14\14-b5-2.cpp" /Fe:14-b5-2.exe /Fo:14-b5-2.obj