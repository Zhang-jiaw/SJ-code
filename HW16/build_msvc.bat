@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d D:\SJ\HW16
if not exist test mkdir test
for %%f in (16-b1-*.cpp) do (
  echo ===== %%f =====
  cl /nologo /W3 /EHsc /Fe:test\%%~nf.exe /Fo:test\%%~nf.obj %%f 2>&1
  echo EXITCODE=%ERRORLEVEL%
)
