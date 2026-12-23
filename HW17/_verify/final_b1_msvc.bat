@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d D:\SJ\HW17
for %%S in (c++14 c++17 c++20) do (
  if not exist _verify\b1_obj_%%S mkdir _verify\b1_obj_%%S
  cl /nologo /W4 /EHsc /permissive- /std:%%S /c /I. /Fo:_verify\b1_obj_%%S\ 17-b1-TString.cpp 17-b1-TStringAdv.cpp 17-b1-main.cpp > _verify\b1_final_x64_%%S.log 2>&1
  if errorlevel 1 (echo MSVC_X64_%%S_FAIL) else (echo MSVC_X64_%%S_PASS)
)
