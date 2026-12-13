@echo off
setlocal
pushd "%~dp0" || exit /b 1
set "vswhere=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "cmake="
if not exist "%vswhere%" goto missing
for /f "usebackq delims=" %%i in (`"%vswhere%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 Microsoft.VisualStudio.Component.VC.CMake.Project -find Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe`) do set "cmake=%%i"
if not defined cmake goto missing

echo Building menu preview...
"%cmake%" -S . -B build/windows --log-level=WARNING || goto failed
"%cmake%" --build build/windows --config Release --target MenuPreview -- /m:1 /nr:false /verbosity:quiet || goto failed
start "" "build\windows\Release\MenuPreview.exe" || goto failed
popd
exit /b 0

:missing
echo Install Visual Studio with Desktop development with C++ and C++ CMake tools for Windows.
:failed
popd
pause
exit /b 1
