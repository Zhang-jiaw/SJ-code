@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d D:\SJ\HW15
if not exist test mkdir test
for %%f in (*.c *.cpp) do (
  echo === %%f ===
  cl /nologo /W4 /EHsc /O2 /Fe:test\%%~nf.exe /Fo:test\%%~nf.obj %%f
  echo EXITCODE=%ERRORLEVEL%
)