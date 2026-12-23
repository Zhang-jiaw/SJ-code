@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d D:\SJ\BigHW
msbuild 12-b10-bmp\12-b10-bmp.vcxproj /t:Build /p:Configuration=Debug /p:Platform=Win32 /nologo /v:minimal 2>&1
echo EXITCODE=%ERRORLEVEL%
