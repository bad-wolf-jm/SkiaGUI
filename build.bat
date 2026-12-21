@echo off

setlocal EnableDelayedExpansion

set build_type=Release
set build_generator=Ninja
set build_target=x64
set install_folder=install
set build_folder=./Build/%build_type%

where /Q cl.exe || (
	set __VSCMD_ARG_NO_LOGO=1
	for /f "tokens=*" %%i in ('"C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath') do set VS=%%i
	if "!VS!" equ "" (
		echo ERROR: MSVC installation not found
		exit /b 1
	)
	call "!VS!\Common7\Tools\vsdevcmd.bat" -arch=x64 -host_arch=%build_target% || exit /b 1
)

cmake -B %build_folder% -G %build_generator% . -Wno-dev -DCMAKE_BUILD_TYPE=%build_type% -DCMAKE_MSVC_RUNTIME_LIBRARY="MultiThreaded$<$<CONFIG:Debug>:Debug>"
cmake --build %build_folder%

