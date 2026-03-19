@echo off
setlocal enabledelayedexpansion

REM --- 
set FILE=.\Version\version.h
set TMP=%FILE%.tmp

if not exist "%FILE%" (
  echo [inc_build] version.h not found: "%FILE%"
  exit /b 1
)

REM --- 
for /f "tokens=3" %%a in ('findstr /r /c:"#define VER_MAJOR " "%FILE%"') do set MAJOR=%%a
for /f "tokens=3" %%a in ('findstr /r /c:"#define VER_MINOR " "%FILE%"') do set MINOR=%%a
for /f "tokens=3" %%a in ('findstr /r /c:"#define VER_PATCH " "%FILE%"') do set PATCH=%%a
for /f "tokens=3" %%a in ('findstr /r /c:"#define VER_BUILD " "%FILE%"') do set BUILD=%%a

if not defined MAJOR echo [inc_build] VER_MAJOR not found& exit /b 1
if not defined MINOR echo [inc_build] VER_MINOR not found& exit /b 1
if not defined PATCH echo [inc_build] VER_PATCH not found& exit /b 1
if not defined BUILD echo [inc_build] VER_BUILD not found& exit /b 1

set /a BUILD=BUILD+1
set "VERSTR=%MAJOR%.%MINOR%.%PATCH%.%BUILD%"

REM --- 
set REPLACED_BUILD=
set REPLACED_FILESTR=
set REPLACED_PRODUCTSTR=

> "%TMP%" (
  for /f "usebackq delims=" %%L in ("%FILE%") do (
    set "line=%%L"
    echo !line!| findstr /r /c:"#define[ ][ ]*VER_BUILD[ ]" >nul
    if not errorlevel 1 (
      echo #define VER_BUILD %BUILD%
    ) else (
      echo !line!| findstr /r /c:"#define[ ][ ]*VER_FILEVERSION_STR[ ]" >nul
      if not errorlevel 1 (
        echo #define VER_FILEVERSION_STR "%VERSTR%"
      ) else (
        echo !line!| findstr /r /c:"#define[ ][ ]*VER_PRODUCTVERSION_STR[ ]" >nul
        if not errorlevel 1 (
          echo #define VER_PRODUCTVERSION_STR "%VERSTR%"
        ) else (
          echo !line!
        )
      )
    )
  )
)

move /y "%TMP%" "%FILE%" >nul
echo [inc_build] Updated: VER_BUILD=%BUILD%, STR="%VERSTR%"
exit /b 0
