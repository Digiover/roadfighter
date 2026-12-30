@echo off
rem Builds Roadfighter.exe (64-bit) with the Visual Studio C++ tools.
rem Usage: build-windows.cmd [SDL folder]   (default: ..\sdl)
rem The SDL folder holds the four extracted "VC" development packages,
rem each in a folder with the name of its zip file.
rem The result is a complete game folder in build\windows.
setlocal
cd /d "%~dp0"

set "SDLROOT=%~1"
if not defined SDLROOT set "SDLROOT=%~dp0..\sdl"
set "SDL=%SDLROOT%\SDL-devel-1.2.15-VC\SDL-1.2.15"
set "IMG=%SDLROOT%\SDL_image-devel-1.2.12-VC\SDL_image-1.2.12"
set "MIX=%SDLROOT%\SDL_mixer-devel-1.2.12-VC\SDL_mixer-1.2.12"
set "TTF=%SDLROOT%\SDL_ttf-devel-2.0.11-VC\SDL_ttf-2.0.11"
for %%D in ("%SDL%" "%IMG%" "%MIX%" "%TTF%") do if not exist "%%~D\lib\x64" (
	echo Missing: %%~D
	exit /b 1
)

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "VSDIR="
for /f "usebackq delims=" %%I in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%I"
if not defined VSDIR (
	echo Visual Studio with the C++ tools was not found.
	exit /b 1
)
set "PATH=%PATH%;%ProgramFiles(x86)%\Microsoft Visual Studio\Installer"
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1

set "OUT=build\windows"
set "OBJ=build\obj"
if not exist "%OUT%" mkdir "%OUT%"
if not exist "%OBJ%" mkdir "%OBJ%"

cl /nologo /MP /O2 /MT /EHsc /W1 /permissive /D_CRT_SECURE_NO_WARNINGS ^
	/I"%SDL%\include" /I"%IMG%\include" /I"%MIX%\include" /I"%TTF%\include" ^
	src\*.cpp src\sge\*.cpp /Fo"%OBJ%\\" /Fe"%OUT%\Roadfighter.exe" ^
	/link /SUBSYSTEM:WINDOWS /IMPLIB:"%OBJ%\Roadfighter.lib" user32.lib ^
	"%SDL%\lib\x64\SDL.lib" "%IMG%\lib\x64\SDL_image.lib" ^
	"%MIX%\lib\x64\SDL_mixer.lib" "%TTF%\lib\x64\SDL_ttf.lib"
if errorlevel 1 exit /b 1

for %%D in ("%SDL%" "%IMG%" "%MIX%" "%TTF%") do (
	copy /y "%%~D\lib\x64\*.dll" "%OUT%" >nul || exit /b 1
	if exist "%%~D\lib\x64\LICENSE*.txt" copy /y "%%~D\lib\x64\LICENSE*.txt" "%OUT%" >nul
)
copy /y "%SDL%\COPYING.txt" "%OUT%\LICENSE.SDL.txt" >nul
for %%D in (graphics maps sound fonts) do (
	xcopy /e /i /y /q "%%D" "%OUT%\%%D" >nul || exit /b 1
)
copy /y LICENSE "%OUT%\LICENSE.txt" >nul || exit /b 1

echo Done: %~dp0%OUT%\Roadfighter.exe
