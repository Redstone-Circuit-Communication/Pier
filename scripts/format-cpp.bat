@echo off
setlocal EnableExtensions DisableDelayedExpansion
chcp 65001 >nul

rem Format C/C++ sources using the repository .clang-format.
rem Usage: format-cpp.bat [--check] [--all | file ...]
rem Default: format changed and untracked files. Paths are relative to the repository root.

set "SCRIPT_DIR=%~dp0"
set "CHECK=0"
set "ALL=0"
set "FAILED=0"
set "FILE_COUNT=0"
set "MATCH_COUNT=0"
set "IN_EXPLICIT=0"
set "FORMATTER="

:parse_options
if "%~1"=="" goto options_done
if /i "%~1"=="--help" goto usage
if /i "%~1"=="-h" goto usage
if /i "%~1"=="--check" (
    set "CHECK=1"
    shift
    goto parse_options
)
if /i "%~1"=="--all" (
    set "ALL=1"
    shift
    goto parse_options
)

:options_done
if "%ALL%"=="1" if not "%~1"=="" goto usage_error
pushd "%SCRIPT_DIR%.." || goto root_error

git rev-parse --show-toplevel >nul 2>nul
if errorlevel 1 (
    echo [error] Git repository was not found from "%CD%".
    set "FAILED=1"
    goto finish
)

call :find_formatter
if errorlevel 1 (
    set "FAILED=1"
    goto finish
)

echo [Pier] clang-format: "%FORMATTER%"
if "%CHECK%"=="1" (echo [Pier] Mode: check) else (echo [Pier] Mode: format)

if "%ALL%"=="1" goto format_all
if not "%~1"=="" goto format_paths
goto format_changed

:format_all
for /f "usebackq delims=" %%F in (`git -c core.quotepath^=false ls-files --cached --others --exclude-standard`) do call :format_file "%%F"
goto finish

:format_changed
for /f "usebackq delims=" %%F in (`git -c core.quotepath^=false diff HEAD --name-only --diff-filter^=ACMRT`) do call :format_file "%%F"
for /f "usebackq delims=" %%F in (`git -c core.quotepath^=false ls-files --others --exclude-standard`) do call :format_file "%%F"
goto finish

:format_paths
set "MATCH_COUNT=0"
set "IN_EXPLICIT=1"
for /f "usebackq delims=" %%F in (`git -c core.quotepath^=false --literal-pathspecs ls-files --cached --others --exclude-standard -- "%~1"`) do call :format_file "%%F"
set "IN_EXPLICIT=0"
if "%MATCH_COUNT%"=="0" (
    echo [error] No eligible C/C++ file matched: "%~1"
    set "FAILED=1"
)
shift
if not "%~1"=="" goto format_paths
goto finish

:format_file
set "FILE=%~1"
set "FILE=%FILE:\=/%"
if /i "%~x1"==".c" goto format_file_supported
if /i "%~x1"==".cc" goto format_file_supported
if /i "%~x1"==".cpp" goto format_file_supported
if /i "%~x1"==".cxx" goto format_file_supported
if /i "%~x1"==".h" goto format_file_supported
if /i "%~x1"==".hh" goto format_file_supported
if /i "%~x1"==".hpp" goto format_file_supported
if /i "%~x1"==".hxx" goto format_file_supported
if /i "%~x1"==".inl" goto format_file_supported
if /i "%~x1"==".ipp" goto format_file_supported
goto :eof

:format_file_supported
if /i "%FILE%"=="packages/pier-abi/include/sdk/abi.h" goto :eof
if /i "%FILE%"=="packages/pier-host/src/Unsupported.gen.cpp" goto :eof
if /i "%FILE%"=="bindings/go/levilamina/include/sdk/abi.h" goto :eof
if /i "%FILE%"=="bindings/zig/include/sdk/abi.h" goto :eof
if /i "%FILE%"=="bindings/go/levilamina/slots_gen.h" goto :eof
if not exist "%FILE%" goto :eof
set /a FILE_COUNT+=1 >nul
if "%IN_EXPLICIT%"=="1" set /a MATCH_COUNT+=1 >nul
if "%CHECK%"=="1" goto format_file_check
"%FORMATTER%" --style=file -i "%FILE%"
goto format_file_result

:format_file_check
"%FORMATTER%" --style=file --dry-run --Werror --ferror-limit=1 "%FILE%"

:format_file_result
if errorlevel 1 (
    echo [error] clang-format failed for "%FILE%".
    set "FAILED=1"
)
goto :eof

:find_formatter
if not defined LLVM_BIN goto find_formatter_path
set "FORMATTER=%LLVM_BIN%\clang-format.exe"
if exist "%FORMATTER%" exit /b 0
echo [error] LLVM_BIN does not contain clang-format.exe: "%LLVM_BIN%"
exit /b 1

:find_formatter_path
for /f "delims=" %%I in ('where clang-format.exe 2^>nul') do if not defined FORMATTER set "FORMATTER=%%I"
if defined FORMATTER exit /b 0
if exist "C:\llvm\bin\clang-format.exe" set "FORMATTER=C:\llvm\bin\clang-format.exe"
if defined FORMATTER exit /b 0
if defined ProgramFiles if exist "%ProgramFiles%\LLVM\bin\clang-format.exe" set "FORMATTER=%ProgramFiles%\LLVM\bin\clang-format.exe"
if defined FORMATTER exit /b 0
for /d %%D in ("D:\Compiler\clang+llvm-*-x86_64-pc-windows-msvc") do if not defined FORMATTER if exist "%%~fD\bin\clang-format.exe" set "FORMATTER=%%~fD\bin\clang-format.exe"
if defined FORMATTER exit /b 0
echo [error] clang-format.exe was not found. Set LLVM_BIN or add it to PATH.
exit /b 1

:finish
if "%FILE_COUNT%"=="0" if "%FAILED%"=="0" echo [Pier] No eligible C/C++ files to format.
if "%FILE_COUNT%" NEQ "0" echo [Pier] Processed %FILE_COUNT% C/C++ file(s).
popd
if "%FAILED%"=="1" exit /b 1
exit /b 0

:root_error
echo [error] Could not enter the repository root.
exit /b 1

:usage
 echo Usage: %~nx0 [--check] [--all ^| file ...]
 echo.
 echo Default: format changed and untracked C/C++ files.
 echo   --check  Check formatting without editing files.
 echo   --all    Format all tracked and untracked C/C++ files; cannot be combined with paths.
 echo   file     Format explicit file(s), relative to the repository root.
 echo.
 echo Set LLVM_BIN to the LLVM bin directory, or add clang-format.exe to PATH.
 exit /b 0

:usage_error
echo [error] --all cannot be combined with explicit file paths.
echo Run format-cpp.bat --help for usage.
exit /b 2
