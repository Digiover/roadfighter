@echo off
rem Builds Roadfighter.exe (64-bit) with the Visual Studio C++ tools.
rem Usage: build-windows.cmd [SDL folder]   (default: ..\sdl3)
rem The SDL folder holds the four extracted "VC" development packages,
rem each in a folder with the name of its zip file.
rem The result is a complete game folder in build\windows.
setlocal
cd /d "%~dp0"

set "SDLROOT=%~1"
if not defined SDLROOT set "SDLROOT=%~dp0..\sdl3"
set "SDL=%SDLROOT%\SDL3-devel-3.4.22-VC\SDL3-3.4.22"
set "IMG=%SDLROOT%\SDL3_image-devel-3.4.10-VC\SDL3_image-3.4.10"
set "MIX=%SDLROOT%\SDL3_mixer-devel-3.2.6-VC\SDL3_mixer-3.2.6"
set "TTF=%SDLROOT%\SDL3_ttf-devel-3.2.2-VC\SDL3_ttf-3.2.2"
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
	"%SDL%\lib\x64\SDL3.lib" "%IMG%\lib\x64\SDL3_image.lib" ^
	"%MIX%\lib\x64\SDL3_mixer.lib" "%TTF%\lib\x64\SDL3_ttf.lib"
if errorlevel 1 exit /b 1

rem Remove the libraries of an earlier build, such as those of SDL2:
del /q "%OUT%\*.dll" "%OUT%\LICENSE*.txt" 2>nul
for %%D in ("%SDL%" "%IMG%" "%MIX%" "%TTF%") do (
	copy /y "%%~D\lib\x64\*.dll" "%OUT%" >nul || exit /b 1
	for %%L in ("%%~D\lib\x64\*.lib") do if exist "%OUT%\%%~nL.dll" copy /y "%%~D\LICENSE.txt" "%OUT%\LICENSE.%%~nL.txt" >nul || exit /b 1
)
for %%D in (graphics maps sound fonts) do (
	xcopy /e /i /y /q "%%D" "%OUT%\%%D" >nul || exit /b 1
)
copy /y LICENSE "%OUT%\LICENSE.txt" >nul || exit /b 1

echo Done: %~dp0%OUT%\Roadfighter.exe
