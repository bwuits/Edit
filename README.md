# EditBar

A lightweight C++ / Win32 API utility that makes the Windows taskbar fully transparent (Clear), blurred (Blur), acrylic (Acrylic), or tinted semi-transparent (Tint).

## Features

- **Clear** (fully transparent)
- **Blur** (blur-behind effect)
- **Acrylic** (acrylic blur effect)
- **Tint** (customizable semi-transparent color using the built-in Windows color picker)
- **Normal** (default Windows taskbar appearance, automatically restored on exit)
- **Multi-monitor support** (`Shell_TrayWnd` and `Shell_SecondaryTrayWnd`)
- **System tray menu**
- **Start with Windows** option (`HKCU\Software\Microsoft\Windows\CurrentVersion\Run`)
- **Persistent configuration** (`%APPDATA%\EditBar\config.ini`)
- Automatically refreshes the taskbar style and tray icon if Explorer restarts

## Download (Pre-built `.exe`)

1. Go to the [Releases](https://github.com/bwuits/Edit/releases) page (or download the `EditBar-Windows-x64` artifact from the latest successful [Actions](https://github.com/bwuits/Edit/actions) run).
2. Download **`EditBar.exe`**.
3. Run `EditBar.exe`; it will appear as an icon in the system tray (bottom-right corner).
4. Right- or left-click the tray icon to switch modes (**Clear**, **Blur**, **Acrylic**, **Tint**, **Normal**), choose a tint color (**Pick Tint Color...**), or toggle **Start with Windows**.

## Building (Windows)

### Option 1: `build.bat`
Run `build.bat` in the repository folder (requires CMake or MinGW `g++`). Output: `build\EditBar.exe`.

### Option 2: CMake + MSVC
```bat
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

### Option 3: MinGW-w64
```bat
g++ -std=c++17 -O2 -DUNICODE -D_UNICODE -DWIN32_LEAN_AND_MEAN -municode -mwindows -static-libgcc -static-libstdc++ src\main.cpp src\taskbar.cpp src\config.cpp -luser32 -lshell32 -ladvapi32 -lcomdlg32 -o build\EditBar.exe
```

## Usage

Once launched, `EditBar.exe` runs silently in the system tray. Click the tray icon to select a taskbar mode, pick a tint color, enable/disable **Start with Windows**, or exit.
