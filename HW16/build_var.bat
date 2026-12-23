@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d D:\SJ\HW16\test\var
for %%f in (*.cpp) do (
  cl /nologo /W3 /EHsc /Fe:%%~nf.exe %%f > %%~nf_msvc.log 2>&1
  echo %%~nf EXIT=%ERRORLEVEL%
)
