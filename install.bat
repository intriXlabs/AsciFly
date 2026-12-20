@echo off
setlocal EnableDelayedExpansion

REM ============================================================
REM install.bat - Compile demoCodes\main.cpp and install as "ascifly"
REM Installs to <BASE_DIR>\intrixlabs\ascifly.exe and creates alias
REM ============================================================

REM ---------- Configuration ----------
set "BIN_NAME=ascifly"
if defined PATH_DIR (
    set "BASE_DIR=%PATH_DIR%"
) else (
    set "BASE_DIR=%LOCALAPPDATA%\Programs"
)
set "INSTALL_DIR=%BASE_DIR%\intrixlabs"
set "SRC_FILE=demoCodes\main.cpp"
REM -----------------------------------

REM ---------- Pre-flight ----------
if not exist "%SRC_FILE%" (
    echo [ERROR] Source file '%SRC_FILE%' not found. Run from repo root.
    exit /b 1
)

where g++ >nul 2>&1
if errorlevel 1 (
    echo [ERROR] g++ not found. Install MinGW-w64 or MSYS2 and add it to PATH.
    exit /b 1
)

REM ---------- Compile ----------
echo [INFO] Compiling %SRC_FILE%...
set "TMP_BIN=%TEMP%\%BIN_NAME%.%RANDOM%.exe"

g++ -O2 -Wall -Wextra -std=c++17 "%SRC_FILE%" -o "%TMP_BIN%"
if errorlevel 1 (
    echo [ERROR] Compilation failed.
    if exist "%TMP_BIN%" del /f /q "%TMP_BIN%"
    exit /b 1
)
echo [INFO] Compilation successful.

REM ---------- Install ----------
echo [INFO] Installing to %INSTALL_DIR%...
if not exist "%INSTALL_DIR%" mkdir "%INSTALL_DIR%"
if errorlevel 1 (
    echo [ERROR] Failed to create %INSTALL_DIR%.
    del /f /q "%TMP_BIN%"
    exit /b 1
)

copy /Y "%TMP_BIN%" "%INSTALL_DIR%\%BIN_NAME%.exe" >nul
if errorlevel 1 (
    echo [ERROR] Failed to copy binary.
    del /f /q "%TMP_BIN%"
    exit /b 1
)
del /f /q "%TMP_BIN%"

echo [INFO] Binary installed at: %INSTALL_DIR%\%BIN_NAME%.exe

REM ---------- Add to PATH (user-level) ----------
REM Windows has no persistent "alias" for cmd/PowerShell the way bash does.
REM The idiomatic equivalent is putting the install dir on the user PATH.

for /f "tokens=2*" %%A in ('reg query "HKCU\Environment" /v Path 2^>nul') do set "USER_PATH=%%B"
if not defined USER_PATH set "USER_PATH="

echo !USER_PATH! | find /I "%INSTALL_DIR%" >nul
if errorlevel 1 (
    if defined USER_PATH (
        setx PATH "!USER_PATH!;%INSTALL_DIR%" >nul
    ) else (
        setx PATH "%INSTALL_DIR%" >nul
    )
    echo [INFO] Added %INSTALL_DIR% to user PATH.
) else (
    echo [INFO] %INSTALL_DIR% already in user PATH.
)

REM ---------- Also add a doskey macro for the current session ----------
REM (optional convenience - aliases only exist per-session in cmd)
doskey %BIN_NAME%="%INSTALL_DIR%\%BIN_NAME%.exe" $* >nul 2>&1

REM ---------- Done ----------
echo [INFO] Installation complete!
echo [INFO] Close and reopen your terminal, then run: %BIN_NAME%
endlocal