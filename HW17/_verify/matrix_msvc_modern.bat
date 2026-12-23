@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d D:\SJ\HW17\_verify
for %%S in (c++17 c++20) do (
  cl /nologo /W4 /EHsc /permissive- /std:%%S /I.. /Fe:m_obj_%%S\extra.exe /Fo:m_obj_%%S\ ..\17-b1-TString.cpp ..\17-b1-TStringAdv.cpp ..\17-b2-date.cpp ..\17-b2-time.cpp ..\17-b2-datetime.cpp extra.cpp > m_obj_%%S\extra.log 2>&1
  if errorlevel 1 (echo MSVC_X64_%%S_EXTRA_COMPILE_FAIL) else (echo MSVC_X64_%%S_EXTRA_COMPILE_PASS & m_obj_%%S\extra.exe)
)
