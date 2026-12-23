@echo off
setlocal enabledelayedexpansion
cd /d D:\SJ\HW17\_verify
for %%V in (vcvars64.bat vcvars32.bat) do (
  call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\%%V" >nul
  if "%%V"=="vcvars64.bat" (set ARCH=x64) else (set ARCH=x86)
  for %%S in (c++14 c++17 c++20) do (
    set TAG=!ARCH!_%%S
    if not exist m_!TAG! mkdir m_!TAG!
    cl /nologo /W4 /EHsc /permissive- /std:%%S /I.. /Fe:m_!TAG!\b1.exe /Fo:m_!TAG!\ ..\17-b1-TString.cpp ..\17-b1-TStringAdv.cpp ..\17-b1-main.cpp > m_!TAG!\b1.log 2>&1
    echo MSVC_!TAG!_B1=%ERRORLEVEL%
    cl /nologo /W4 /EHsc /permissive- /std:%%S /I.. /Fe:m_!TAG!\b2.exe /Fo:m_!TAG!\ ..\17-b2-date.cpp ..\17-b2-time.cpp ..\17-b2-datetime.cpp 17-b2-main.cpp > m_!TAG!\b2.log 2>&1
    echo MSVC_!TAG!_B2=%ERRORLEVEL%
  )
)
