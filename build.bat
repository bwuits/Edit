@echo off
setlocal

where cmake >nul 2>&1
if %errorlevel%==0 (
    echo [EditBar] Building with CMake...
    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release
    if %errorlevel%==0 (
        echo [EditBar] Build succeeded! Check build\ or build\Release\EditBar.exe
    )
    exit /b %errorlevel%
)

where g++ >nul 2>&1
if %errorlevel%==0 (
    echo [EditBar] Building with MinGW g++...
    if not exist build mkdir build
    g++ -std=c++17 -O2 -Wall -Wextra -DUNICODE -D_UNICODE -DWIN32_LEAN_AND_MEAN -municode -mwindows -static-libgcc -static-libstdc++ ^
        src\main.cpp src\taskbar.cpp src\config.cpp ^
        -luser32 -lshell32 -ladvapi32 -lcomdlg32 ^
        -o build\EditBar.exe
    if %errorlevel%==0 (
        echo [EditBar] Build succeeded: build\EditBar.exe
    )
    exit /b %errorlevel%
)

echo [EditBar] Neither CMake nor g++ found in PATH.
echo Install Visual Studio Build Tools (C++) or MinGW-w64 and try again.
exit /b 1
