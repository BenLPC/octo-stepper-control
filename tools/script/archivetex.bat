@echo off
setlocal

set /p "osc_version=Enter the version to archive: "
if not defined osc_version (
    echo Version cannot be empty.
    exit /b 1
)

set "source=%~dp0..\..\doc\latex\src\main.tex"
set "archive_dir=%~dp0..\..\doc\latex\src\archive"
set "archive_file=%archive_dir%\%osc_version%.tex"

if not exist "%source%" (
    echo TeX source not found: "%source%"
    exit /b 1
)

if not exist "%archive_dir%" mkdir "%archive_dir%"
if errorlevel 1 (
    echo Failed to create archive directory: "%archive_dir%"
    exit /b 1
)

if exist "%archive_file%" (
    echo Archive already exists: "%archive_file%"
    exit /b 1
)

copy "%source%" "%archive_file%" >nul
if errorlevel 1 (
    echo Failed to archive main.tex.
    exit /b 1
)

echo Archived main.tex as "%archive_file%".
endlocal
