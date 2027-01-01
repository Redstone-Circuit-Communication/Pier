@echo off
setlocal EnableExtensions
chcp 65001 >nul

rem Build the repository from a clean checkout or from its scripts directory.
rem Default: incremental Windows x64 release build for the server target.
rem Usage: build.bat [server^|client] [--rebuild] [--jobs N] [--update-repo] [--project] [--no-pause]

set "TARGET_TYPE=server"
set "REBUILD=0"
set "UPDATE_REPO=0"
set "GENERATE_PROJECT=0"
set "PAUSE_AT_END=1"
set "JOBS="
set "PUSHED=0"
set "SCRIPT_DIR=%~dp0"

:parse_args
if "%~1"=="" goto args_done
if /i "%~1"=="--help" goto usage
if /i "%~1"=="-h" goto usage
if /i "%~1"=="server" (
    set "TARGET_TYPE=server"
    shift
    goto parse_args
)
if /i "%~1"=="client" (
    set "TARGET_TYPE=client"
    shift
    goto parse_args
)
if /i "%~1"=="--rebuild" (
    set "REBUILD=1"
    shift
    goto parse_args
)
if /i "%~1"=="--jobs" (
    if "%~2"=="" goto usage_error
    set "JOBS=--jobs=%~2"
    shift
    shift
    goto parse_args
)
if /i "%~1"=="--update-repo" (
    set "UPDATE_REPO=1"
    shift
    goto parse_args
)
if /i "%~1"=="--project" (
    set "GENERATE_PROJECT=1"
    shift
    goto parse_args
)
if /i "%~1"=="--no-pause" (
    set "PAUSE_AT_END=0"
    shift
    goto parse_args
)
echo [error] Unknown argument: %~1
goto usage_error

:usage
echo Usage: %~nx0 [server^|client] [--rebuild] [--jobs N] [--update-repo] [--project] [--no-pause]
echo.
echo Default is an incremental Windows x64 release build of the server target.
echo   --rebuild      Force xmake to rebuild all targets.
echo   --jobs N       Compile at most N files at once. Fewer need less memory.
echo   --update-repo  Update xmake package repositories before configuring.
echo   --project      Regenerate compile_commands.json before configuring.
echo   --no-pause     Do not wait for a keypress after the build.
exit /b 0

:usage_error
echo.
echo Run "%~nx0 --help" for usage.
exit /b 2

:args_done
pushd "%SCRIPT_DIR%.." || goto failed
set "PUSHED=1"
echo [Pier] Repository: %CD%
echo [Pier] Target: %TARGET_TYPE% ^| Windows x64 ^| release

rem Keep the toolset ABI-compatible with the host. Set VSVCVARS to override the
rem default discovery when VS 2022 is installed in a non-standard location.
if not defined VSVCVARS for %%E in (BuildTools Community Professional Enterprise) do if not defined VSVCVARS if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\%%E\VC\Auxiliary\Build\vcvars64.bat" set "VSVCVARS=%ProgramFiles(x86)%\Microsoft Visual Studio\2022\%%E\VC\Auxiliary\Build\vcvars64.bat"
set "VCVARS=%VSVCVARS%"
if not exist "%VCVARS%" (
    echo [error] Visual Studio 2022 x64 build environment was not found: "%VCVARS%"
    echo Set VSVCVARS to the full path of its vcvars64.bat to use a custom installation.
    goto failed
)
call "%VCVARS%"
if errorlevel 1 (
    echo [error] Initializing the Visual Studio build environment failed.
    goto failed
)

rem Preserve an explicit LLVM_BIN setting; otherwise discover clang-cl from PATH.
if defined LLVM_BIN goto check_llvm
if exist "C:\llvm\bin\clang-cl.exe" set "LLVM_BIN=C:\llvm\bin"
if defined LLVM_BIN goto check_llvm
for /d %%D in ("D:\Compiler\clang+llvm-*-x86_64-pc-windows-msvc") do if not defined LLVM_BIN if exist "%%~fD\bin\clang-cl.exe" set "LLVM_BIN=%%~fD\bin"
if defined LLVM_BIN goto check_llvm
for /f "delims=" %%I in ('where clang-cl.exe 2^>nul') do if not defined LLVM_BIN set "LLVM_BIN=%%~dpI"
if not defined LLVM_BIN (
    echo [error] clang-cl was not found. Add LLVM's bin directory to PATH or set LLVM_BIN.
    goto failed
)

:check_llvm
if not exist "%LLVM_BIN%\clang-cl.exe" (
    echo [error] LLVM_BIN does not contain clang-cl.exe: "%LLVM_BIN%"
    goto failed
)
set "PATH=%LLVM_BIN%;%PATH%"

where xmake.exe >nul 2>nul
if errorlevel 1 (
    echo [error] xmake.exe was not found on PATH.
    goto failed
)

if "%UPDATE_REPO%"=="1" (
    echo [Pier] Updating xmake package repositories...
    xmake repo -u || goto xmake_failed
)

if "%GENERATE_PROJECT%"=="1" (
    echo [Pier] Generating compile_commands.json...
    xmake project -k compile_commands || goto xmake_failed
)

rem A failing xmake exits with -1. An errorlevel test for 1 or more misses that, so each call
rem branches on failure by itself.
echo [Pier] Configuring xmake...
xmake f -p windows -a x64 -m release --vs=2022 --toolchain=clang-cl --target_type=%TARGET_TYPE% -y || goto xmake_failed

if "%REBUILD%"=="1" (
    echo [Pier] Rebuilding all targets...
    xmake -r -y %JOBS% || goto xmake_failed
) else (
    echo [Pier] Building incrementally...
    xmake -y %JOBS% || goto xmake_failed
)

echo.
echo [Pier] Build succeeded.
set "RESULT=0"
goto done

:xmake_failed
set "RESULT=%ERRORLEVEL%"
echo.
echo [error] BUILD FAILED. xmake exit code %RESULT%. Any DLL already there is from an earlier build.
rem Never negative from here, for whoever calls this script.
if %RESULT% lss 1 set "RESULT=1"
goto done

:failed
set "RESULT=1"

:done
if "%PUSHED%"=="1" popd
if "%PAUSE_AT_END%"=="1" if not defined CI if not defined GITHUB_ACTIONS (
    echo.
    pause
)
exit /b %RESULT%
