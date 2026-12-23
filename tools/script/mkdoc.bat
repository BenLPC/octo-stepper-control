REM Disclaimer: this file was largely AI-generated.
@echo off
setlocal

echo Making OSC documentation

set "repo_root=%~dp0..\.."
set "build_root=%repo_root%\doc\latex\build"

for /f "delims=" %%i in ('powershell -NoProfile -Command "Get-Date -Format 'yyyy-MM-dd_HH-mm-ss'"') do set "build_name=%%i"
if not defined build_name (
    echo Failed to generate the build directory name.
    exit /b 1
)

set "output_dir=%build_root%\%build_name%"
mkdir "%output_dir%" 2>nul
if errorlevel 1 (
    echo Failed to create build directory: "%output_dir%"
    exit /b 1
)

copy /y "%repo_root%\doc\latex\src\main.tex" "%output_dir%\main.tex" >nul
if errorlevel 1 (
    echo Failed to copy main.tex.
    exit /b 1
)

pushd "%output_dir%"
set /p osc_version="Enter the version: "
if not defined osc_version (
    popd
    echo Version cannot be empty.
    exit /b 1
)

pdflatex -interaction=nonstopmode -halt-on-error main.tex
if errorlevel 1 (
    popd
    echo LaTeX compilation failed.
    exit /b 1
)

move /y "main.pdf" "%osc_version%.pdf" >nul
if errorlevel 1 (
    popd
    echo Failed to rename main.pdf.
    exit /b 1
)

copy /y "%osc_version%.pdf" "%repo_root%\doc\pdf\" >nul
if errorlevel 1 (
    popd
    echo Failed to copy the PDF to doc\pdf.
    exit /b 1
)

popd
echo Documentation created: "%repo_root%\doc\pdf\%osc_version%.pdf"
endlocal
