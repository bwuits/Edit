# EditBar

Windows görev çubuğunu (taskbar) tamamen şeffaf, bulanık (Blur), akrilik (Acrylic) veya renkli yarı saydam (Tint) yapan hafif bir C++ / Win32 API uygulaması.

## Özellikler

- **Tamamen Şeffaf (Clear)**
- **Bulanık (Blur)**
- **Akrilik (Acrylic)**
- **Renkli Yarı Saydam (Tint)** — yerleşik Windows renk seçici ile
- **Normal (Varsayılan)** moda tek tıkla dönüş (çıkışta otomatik geri yüklenir)
- **Çoklu monitör desteği** (`Shell_TrayWnd` ve `Shell_SecondaryTrayWnd`)
- **Sistem tepsisi (Tray)** menüsü
- **Windows ile Başlat** seçeneği (`HKCU\Software\Microsoft\Windows\CurrentVersion\Run`)
- **Ayar kaydetme** (`%APPDATA%\EditBar\config.ini`)
- Explorer yeniden başlatıldığında stili ve tepsi simgesini otomatik yenileme

## İndirme (Hazır `.exe`)

1. [Releases](https://github.com/bwuits/Edit/releases) sayfasına gidin.
2. Son sürümden **`EditBar.exe`** dosyasını indirin.
3. `EditBar.exe` dosyasını çalıştırın; uygulama sistem tepsisinde (sağ alt köşe) simge olarak açılır.
4. Simgeye sağ veya sol tıklayarak mod seçebilir (**Clear**, **Blur**, **Acrylic**, **Tint**, **Normal**), **Tint Rengini Seç...** diyebilir ve **Windows ile Başlat** seçeneğini açabilirsiniz.

## Derleme (Windows)

### Seçenek 1: `build.bat`
Depo klasöründe `build.bat` dosyasını çalıştırın (CMake veya MinGW `g++` gerektirir). Çıktı: `build\EditBar.exe`.

### Seçenek 2: CMake + MSVC
```bat
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

### Seçenek 3: MinGW-w64
```bat
g++ -std=c++17 -O2 -DUNICODE -D_UNICODE -DWIN32_LEAN_AND_MEAN -municode -mwindows -static-libgcc -static-libstdc++ src\main.cpp src\taskbar.cpp src\config.cpp -luser32 -lshell32 -ladvapi32 -lcomdlg32 -o build\EditBar.exe
```

## Kullanım

`EditBar.exe` çalıştırıldığında sistem tepsisinde görünür. Simgeye sağ veya sol tıklayarak mod seçebilir, Tint rengini değiştirebilir veya Windows ile başlatma ayarını açıp kapatabilirsiniz.
