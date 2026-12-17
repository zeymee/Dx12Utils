@echo off
setlocal
set "CONFIG=%~1"
set "BUILD_DIR=%~2"
set "MODE=%~3"

call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cmake -S "%~dp0..\test" -B "%BUILD_DIR%" -G Ninja -DCMAKE_BUILD_TYPE=%CONFIG% || exit /b 1
cmake --build "%BUILD_DIR%" || exit /b 1

for %%D in (dxcompiler.dll dxil.dll clang_rt.asan_dynamic-x86_64.dll) do call :copy_dll %%D

if /I "%MODE%"=="--build-only" exit /b 0
"%BUILD_DIR%\Dx12UtilsTests.exe"
exit /b %ERRORLEVEL%

:copy_dll
if exist "%BUILD_DIR%\%~1" exit /b 0
for /f "delims=" %%P in ('where %~1 2^>nul') do (
    copy /Y "%%P" "%BUILD_DIR%\" >nul
    exit /b 0
)
exit /b 0
