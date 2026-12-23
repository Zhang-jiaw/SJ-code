@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d D:\SJ\HW16\_verify
cl /nologo /EHsc /W4 /source-charset:.936 /execution-charset:.936 /Fe:b2-1-m.exe /I D:\SJ\HW16 D:\SJ\HW16\16-b2-1.cpp 1>cl-b2-1m.log 2>&1
cl /nologo /EHsc /W4 /source-charset:.936 /execution-charset:.936 /Fe:b2-1-f.exe /I D:\SJ\HW16\_verify\friend D:\SJ\HW16\16-b2-1.cpp 1>cl-b2-1f.log 2>&1
cl /nologo /EHsc /W4 /source-charset:.936 /execution-charset:.936 /Fe:b2-2.exe /I D:\SJ\HW16 D:\SJ\HW16\16-b2-2.cpp 1>cl-b2-2.log 2>&1
cl /nologo /EHsc /W4 /source-charset:.936 /execution-charset:.936 /Fe:b3-1.exe D:\SJ\HW16\16-b3-1.cpp 1>cl-b3-1.log 2>&1
cl /nologo /EHsc /W4 /source-charset:.936 /execution-charset:.936 /Fe:b3-2.exe D:\SJ\HW16\16-b3-2.cpp 1>cl-b3-2.log 2>&1
cl /nologo /EHsc /W4 /source-charset:.936 /execution-charset:.936 /Fe:b4.exe /I D:\SJ\HW16 D:\SJ\HW16\_verify\16-b4-main-nokeys.cpp D:\SJ\HW16\16-b4.cpp 1>cl-b4.log 2>&1
