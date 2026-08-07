@echo off
setlocal EnableExtensions
set "EXIT_CODE=0"
pushd "%~dp0"
if errorlevel 1 (
  echo Error: cannot open the project directory.
  endlocal & exit /b 1
)
where cl >nul 2>nul
if errorlevel 1 (
  echo Error: run this from an x64 Native Tools Command Prompt for Visual Studio.
  set "EXIT_CODE=1"
  goto cleanup
)
where rc >nul 2>nul
if errorlevel 1 (
  echo Error: Windows SDK resource compiler rc.exe was not found.
  set "EXIT_CODE=1"
  goto cleanup
)
if not exist build-msvc mkdir build-msvc
if errorlevel 1 (
  echo Error: cannot create build-msvc.
  set "EXIT_CODE=1"
  goto cleanup
)
if not exist dist mkdir dist
if errorlevel 1 (
  echo Error: cannot create dist.
  set "EXIT_CODE=1"
  goto cleanup
)
rc /nologo /i src /fo build-msvc\InputCheck.res src\resources.rc
if errorlevel 1 (
  set "EXIT_CODE=1"
  goto cleanup
)
cl /nologo /std:c++20 /utf-8 /W4 /permissive- /EHs-c- /GR- /DUNICODE /D_UNICODE /DWIN32_LEAN_AND_MEAN /DNOMINMAX /DWINVER=0x0A00 /D_WIN32_WINNT=0x0A00 /O2 /MT /Gy /Gw /Fo:build-msvc\InputCheck.obj /Fe:dist\InputCheck.exe src\main.cpp build-msvc\InputCheck.res /link /MANIFEST:NO /SUBSYSTEM:WINDOWS /OPT:REF /OPT:ICF user32.lib gdi32.lib
if errorlevel 1 set "EXIT_CODE=1"
:cleanup
del /q build-msvc\InputCheck.obj build-msvc\InputCheck.res >nul 2>nul
if not "%EXIT_CODE%"=="0" goto finish
echo Built dist\InputCheck.exe
:finish
popd
endlocal & exit /b %EXIT_CODE%
