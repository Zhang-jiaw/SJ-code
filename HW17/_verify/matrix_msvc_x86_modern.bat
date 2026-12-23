@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
cd /d D:\SJ\HW17\_verify
for %%S in (c++17 c++20) do (
  if not exist m_x86_obj_%%S mkdir m_x86_obj_%%S
  cl /nologo /W4 /EHsc /permissive- /std:%%S /I.. /c /Fo:m_x86_obj_%%S\ ..\17-b1-TString.cpp ..\17-b1-TStringAdv.cpp ..\17-b2-date.cpp ..\17-b2-time.cpp ..\17-b2-datetime.cpp > m_x86_obj_%%S\mods.log 2>&1
  if errorlevel 1 (echo MSVC_X86_%%S_MODULES_FAIL) else (echo MSVC_X86_%%S_MODULES_PASS)
  cl /nologo /W4 /EHsc /permissive- /std:%%S /I.. /Fe:m_x86_obj_%%S\extra.exe /Fo:m_x86_obj_%%S\ ..\17-b1-TString.cpp ..\17-b1-TStringAdv.cpp ..\17-b2-date.cpp ..\17-b2-time.cpp ..\17-b2-datetime.cpp extra.cpp > m_x86_obj_%%S\extra.log 2>&1
  if errorlevel 1 (echo MSVC_X86_%%S_EXTRA_FAIL) else (echo MSVC_X86_%%S_EXTRA_PASS & m_x86_obj_%%S\extra.exe)
)
