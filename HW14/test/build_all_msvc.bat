@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
set "INCLUDE=%INCLUDE%;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\ucrt;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\shared;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\um;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\winrt;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\cppwinrt"
set "LIB=%LIB%;C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\ucrt\x64;C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\um\x64"
cd /d "D:\SJ\HW14\test\msvc"
echo === MSVC cl (b1,b2,b3,b4,b5-2) ===
for %%f in (14-b1 14-b2 14-b3 14-b4 14-b5-2) do (
  cl /nologo /W4 /EHsc /std:c++17 "D:\SJ\HW14\%%f.cpp" /Fe:%%f.exe /Fo:%%f.obj
)
echo === MSVC cl (b5-1 C) ===
cl /nologo /W4 /std:c11 "D:\SJ\HW14\14-b5-1.c" /Fe:14-b5-1.exe /Fo:14-b5-1.obj