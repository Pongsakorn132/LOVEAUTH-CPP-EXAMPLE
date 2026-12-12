@echo off
setlocal enabledelayedexpansion
pushd "%~dp0"

echo ================================================================
echo   LOVECHEATAUTH C++20 Example - Release x64 Builder
echo ================================================================
echo.

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "!VSWHERE!" set "VSWHERE=%ProgramFiles%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "!VSWHERE!" (
    echo [ERROR] Visual Studio Installer not found. Install Visual Studio C++ Build Tools.
    popd
    pause
    exit /b 1
)

for /f "usebackq tokens=*" %%i in (`"!VSWHERE!" -latest -property installationPath`) do set "VS_PATH=%%i"
if not defined VS_PATH (
    echo [ERROR] No Visual Studio C++ installation found.
    popd
    pause
    exit /b 1
)

set "VCVARS=!VS_PATH!\VC\Auxiliary\Build\vcvars64.bat"
if not exist "!VCVARS!" (
    echo [ERROR] vcvars64.bat not found at !VCVARS!
    popd
    pause
    exit /b 1
)

call "!VCVARS!" >nul 2>&1

echo [*] Compiling src\main.cpp -> LoveAuthExample.exe (Release x64)...
cl.exe /nologo /std:c++20 /EHsc /utf-8 /MD /O2 /Ob2 /Oi /Ot /GS /GR- /guard:cf /Gw /Gy /Brepro /W4 /DNDEBUG ^
    /I include src\main.cpp /Fo:main.obj /Fe:"LoveAuthExample.exe" ^
    /link /LIBPATH:lib /GUARD:CF /DYNAMICBASE /HIGHENTROPYVA /NXCOMPAT /CETCOMPAT /OPT:REF /OPT:ICF /DEBUG:NONE /RELEASE /Brepro ^
    LoveAuth.lib wininet.lib bcrypt.lib crypt32.lib user32.lib

if %errorlevel% neq 0 (
    echo.
    echo [ERROR] Build failed!
    if exist main.obj del /q main.obj >nul 2>&1
    popd
    pause
    exit /b 1
)

if exist main.obj del /q main.obj >nul 2>&1

echo.
echo [SUCCESS] Built: %~dp0LoveAuthExample.exe
echo ================================================================
popd
if /i "%~1" neq "--nopause" pause
