@echo off
setlocal

if "%~1"=="" (
    set /p "msg=Enter commit message: "
) else (
    set "msg=%~1"
)

if not defined msg (
    echo Error: Commit message cannot be empty.
    exit /b 1
)

git add .
if errorlevel 1 exit /b 1

git commit -m "%msg%"
if errorlevel 1 exit /b 1

git push
if errorlevel 1 exit /b 1

echo.
echo Successfully pushed to GitHub!
pause
