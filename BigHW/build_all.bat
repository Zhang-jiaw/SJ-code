@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d D:\SJ\BigHW
msbuild BigHW_1.slnx /t:Build /p:Configuration=Debug /p:Platform=x86 /nologo /v:minimal 2>&1
echo SLN_EXIT=%ERRORLEVEL%
