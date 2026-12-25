@echo off
setlocal
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
if errorlevel 1 exit /b 1

set WDK_INC=C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0
set WDK_LIB=C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\km\x64

cl.exe /c /W4 /WX /GS /guard:cf /Gy /Z7 /O2 /Oi /I "%WDK_INC%\km" /I "%WDK_INC%\km\crt" /I "%WDK_INC%\shared" /D _AMD64_ /D _WIN64 /D _KERNEL_MODE /D POOL_NX_OPTIN=1 /Fo"%~dp0main.obj" "%~dp0main.c"
if errorlevel 1 exit /b 1

link.exe /DRIVER /SUBSYSTEM:NATIVE /ENTRY:DriverEntry /GUARD:CF /OUT:"%~dp0hyv_early_fixed.sys" "%~dp0main.obj" /LIBPATH:"%WDK_LIB%" ntoskrnl.lib BufferOverflowK.lib wdmsec.lib
if errorlevel 1 exit /b 1

del /q "%~dp0main.obj" >nul 2>&1
if exist "%~dp0winver_patch.sys" del /q "%~dp0winver_patch.sys" >nul 2>&1
