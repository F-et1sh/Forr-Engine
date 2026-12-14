@echo off
setlocal

:: copy some needed files ( for example, '' ) to 'Files\Engine\Resources\Shaders\Common'.
:: this script can't be called from the Explorer.
:: it must be called from MS Visual Studio when build as Post Build Event

set "SOLUTION_DIR=%~1"
if "%SOLUTION_DIR:~-1%"=="\" set "SOLUTION_DIR=%SOLUTION_DIR:~0,-1%"

set "SHADERS_DIR=%SOLUTION_DIR%\Files\Engine\Resources\Shaders\Common"
set "GRAPHICS_DIR=%SOLUTION_DIR%\ForrPlayer\Include\Forr\Graphics"

if not exist "%SHADERS_DIR%" (
    mkdir "%SHADERS_DIR%"
)

copy /y "%GRAPHICS_DIR%\Shared.hpp" "%SHADERS_DIR%\Shared.hpp" >nul