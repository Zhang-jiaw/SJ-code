@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d D:\SJ\HW17\_verify
if not exist b1obj mkdir b1obj
if not exist b2obj mkdir b2obj
cl /nologo /W4 /EHsc /I.. /Fe:b1_msvc.exe /Fo:b1obj\ ..\17-b1-TString.cpp ..\17-b1-TStringAdv.cpp ..\17-b1-main.cpp > b1_msvc.log 2>&1
echo B1_EXIT=%ERRORLEVEL%
cl /nologo /W4 /EHsc /I.. /Fe:b2_msvc.exe /Fo:b2obj\ ..\17-b2-date.cpp ..\17-b2-time.cpp ..\17-b2-datetime.cpp 17-b2-main.cpp > b2_msvc.log 2>&1
echo B2_EXIT=%ERRORLEVEL%
