@echo off
setlocal enabledelayedexpansion
pushd "%~dp0"

set "NO_PAUSE=0"
if /i "%~1"=="--nopause" set "NO_PAUSE=1"
if /i "%~1"=="--no-pause" set "NO_PAUSE=1"

echo ================================================================
echo   LOVECHEATAUTH C++20 Example - Release x64 Builder ^(Zero-Python^)
echo   ^(Auto Zero-Magic RCDATA Pack + Release /MAP + VMProtect .vmp^)
echo ================================================================
echo.

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "!VSWHERE!" set "VSWHERE=%ProgramFiles%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "!VSWHERE!" (
    echo [ERROR] Visual Studio Installer not found. Install Visual Studio C++ Build Tools.
    popd
    if "!NO_PAUSE!"=="0" pause
    exit /b 1
)

for /f "usebackq tokens=*" %%i in (`"!VSWHERE!" -latest -property installationPath`) do set "VS_PATH=%%i"
if not defined VS_PATH (
    echo [ERROR] No Visual Studio C++ installation found.
    popd
    if "!NO_PAUSE!"=="0" pause
    exit /b 1
)

set "VCVARS=!VS_PATH!\VC\Auxiliary\Build\vcvars64.bat"
if not exist "!VCVARS!" (
    echo [ERROR] vcvars64.bat not found at !VCVARS!
    popd
    if "!NO_PAUSE!"=="0" pause
    exit /b 1
)

call "!VCVARS!" >nul 2>&1

if not exist "build" mkdir "build"

set "PACK_EXE=tools\LoveAuthPack.exe"
set "VMPGEN_EXE=tools\LoveAuthVmpGen.exe"
if not exist "!PACK_EXE!" (
    echo [ERROR] Native resource packer missing: !PACK_EXE!
    popd
    if "!NO_PAUSE!"=="0" pause
    exit /b 1
)
if not exist "!VMPGEN_EXE!" (
    echo [ERROR] Native VMP generator missing: !VMPGEN_EXE!
    popd
    if "!NO_PAUSE!"=="0" pause
    exit /b 1
)

echo [*] Step 1/4: Encrypting RCDATA resources via LoveAuthPack.exe...
"!PACK_EXE!" --manifest resources\manifest.json --key-file resources\rx_key.local --out-dir build\res_blobs --rc-out build\resources_blob.rc
if %errorlevel% neq 0 (
    echo [ERROR] Resource encryption failed!
    popd
    if "!NO_PAUSE!"=="0" pause
    exit /b 1
)

echo.
echo [*] Step 2/4: Compiling Windows resource script ^(rc.exe^)...
rc.exe /nologo /fo build\resources_blob.res build\resources_blob.rc
if %errorlevel% neq 0 (
    echo [ERROR] Resource compilation failed!
    popd
    if "!NO_PAUSE!"=="0" pause
    exit /b 1
)

echo.
echo [*] Step 3/4: Compiling src\main.cpp -^> LoveAuthExample.exe ^(Release x64 + /MAP^)...
cl.exe /nologo /std:c++20 /EHsc /utf-8 /MD /O2 /Ob2 /Oi /Ot /GS /GR- /guard:cf /Gw /Gy /Brepro /W4 /DNDEBUG ^
    /I include src\main.cpp build\resources_blob.res /Fo:build\main.obj /Fe:"LoveAuthExample.exe" ^
    /link /LIBPATH:lib /GUARD:CF /DYNAMICBASE /HIGHENTROPYVA /NXCOMPAT /CETCOMPAT /OPT:REF /OPT:ICF /DEBUG:NONE /RELEASE /Brepro /MAP:LoveAuthExample.map ^
    LoveAuth.lib winhttp.lib bcrypt.lib crypt32.lib user32.lib

if %errorlevel% neq 0 (
    echo.
    echo [ERROR] Build failed!
    if exist build\main.obj del /q build\main.obj >nul 2>&1
    popd
    if "!NO_PAUSE!"=="0" pause
    exit /b 1
)
if exist build\main.obj del /q build\main.obj >nul 2>&1

echo.
echo [*] Step 4/4: Generating VMProtect project ^(.vmp^) via LoveAuthVmpGen.exe...
"!VMPGEN_EXE!" --map LoveAuthExample.map --input LoveAuthExample.exe --output LoveAuthExample_vmp.exe --vmp-out LoveAuthExample.exe.vmp --extra-ultra "ProtectedFeatureDemo" --auto-run-vmp
if %errorlevel% neq 0 (
    echo [ERROR] LoveAuthVmpGen.exe failed!
    popd
    if "!NO_PAUSE!"=="0" pause
    exit /b 1
)

echo.
echo ================================================================
echo [SUCCESS] Built successfully ^(Zero-Python^)!
echo   Executable    : %~dp0LoveAuthExample.exe
echo   Linker Map    : %~dp0LoveAuthExample.map
echo   VMP Project   : %~dp0LoveAuthExample.exe.vmp
if exist "%~dp0LoveAuthExample_vmp.exe" (
    echo   VMP Protected : %~dp0LoveAuthExample_vmp.exe
)
if exist "%~dp0resources\rx_key.local" (
    set /p RX_KEY=<"%~dp0resources\rx_key.local"
    echo   Dashboard Key : Variable "rx" ^(authed_only=1^) = !RX_KEY!
)
echo ================================================================
popd
if "!NO_PAUSE!"=="0" pause
exit /b 0
