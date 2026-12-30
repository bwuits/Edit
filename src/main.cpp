#include "config.h"
#include "taskbar.h"

#include <windows.h>
#include <shellapi.h>
#include <commdlg.h>

namespace {

constexpr wchar_t kWindowClass[] = L"EditBarHiddenWindow";
constexpr wchar_t kMutexName[] = L"Local\\EditBarSingleInstanceMutex";

constexpr UINT WM_TRAYICON = WM_APP + 1;
constexpr UINT_PTR TIMER_REAPPLY = 1;
constexpr UINT kReapplyIntervalMs = 250; // Keeps taskbar style intact when Explorer refreshes

enum MenuId : UINT {
    IDM_MODE_NORMAL = 1001,
    IDM_MODE_CLEAR = 1002,
    IDM_MODE_BLUR = 1003,
    IDM_MODE_ACRYLIC = 1004,
    IDM_MODE_TINT = 1005,
    IDM_PICK_TINT_COLOR = 1010,
    IDM_AUTOSTART = 1020,
    IDM_EXIT = 1099
};

AppConfig g_config{};
NOTIFYICONDATAW g_nid{};
UINT g_taskbarCreatedMsg = 0;

uint32_t ColorRefToABGR(COLORREF color, uint8_t alpha) {
    uint32_t r = GetRValue(color);
    uint32_t g = GetGValue(color);
    uint32_t b = GetBValue(color);
    return (static_cast<uint32_t>(alpha) << 24) | (b << 16) | (g << 8) | r;
}

COLORREF ABGRToColorRef(uint32_t abgr) {
    uint8_t r = static_cast<uint8_t>(abgr & 0xFF);
    uint8_t g = static_cast<uint8_t>((abgr >> 8) & 0xFF);
    uint8_t b = static_cast<uint8_t>((abgr >> 16) & 0xFF);
    return RGB(r, g, b);
}

void AddTrayIcon(HWND hwnd) {
    g_nid = {};
    g_nid.cbSize = sizeof(NOTIFYICONDATAW);
    g_nid.hWnd = hwnd;
    g_nid.uID = 1;
    g_nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    g_nid.uCallbackMessage = WM_TRAYICON;
    g_nid.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wcscpy_s(g_nid.szTip, L"EditBar - Windows Şeffaf Görev Çubuğu");
    Shell_NotifyIconW(NIM_ADD, &g_nid);
}

void RemoveTrayIcon() {
    Shell_NotifyIconW(NIM_DELETE, &g_nid);
}

void ShowContextMenu(HWND hwnd) {
    HMENU menu = CreatePopupMenu();
    if (!menu) return;

    AppendMenuW(menu, MF_STRING, IDM_MODE_NORMAL, L"Normal (Varsayılan)");
    AppendMenuW(menu, MF_STRING, IDM_MODE_CLEAR, L"Tamamen Şeffaf (Clear)");
    AppendMenuW(menu, MF_STRING, IDM_MODE_BLUR, L"Bulanık (Blur)");
    AppendMenuW(menu, MF_STRING, IDM_MODE_ACRYLIC, L"Akrilik (Acrylic)");
    AppendMenuW(menu, MF_STRING, IDM_MODE_TINT, L"Renkli Yarı Saydam (Tint)");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, IDM_PICK_TINT_COLOR, L"Tint Rengini Seç...");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, IDM_AUTOSTART, L"Windows ile Başlat");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, IDM_EXIT, L"Çıkış");

    UINT checkedId = IDM_MODE_CLEAR;
    switch (g_config.style.mode) {
        case TaskbarMode::Normal:  checkedId = IDM_MODE_NORMAL; break;
        case TaskbarMode::Clear:   checkedId = IDM_MODE_CLEAR; break;
        case TaskbarMode::Blur:    checkedId = IDM_MODE_BLUR; break;
        case TaskbarMode::Acrylic: checkedId = IDM_MODE_ACRYLIC; break;
        case TaskbarMode::Tint:    checkedId = IDM_MODE_TINT; break;
    }
    CheckMenuRadioItem(menu, IDM_MODE_NORMAL, IDM_MODE_TINT, checkedId, MF_BYCOMMAND);

    if (IsAutostartEnabled()) {
        CheckMenuItem(menu, IDM_AUTOSTART, MF_BYCOMMAND | MF_CHECKED);
    }

    POINT pt{};
    GetCursorPos(&pt);
    SetForegroundWindow(hwnd);
    TrackPopupMenu(menu, TPM_BOTTOMALIGN | TPM_LEFTALIGN | TPM_RIGHTBUTTON, pt.x, pt.y, 0, hwnd, nullptr);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);
}

void PickTintColor(HWND hwnd) {
    static COLORREF customColors[16] = {};
    CHOOSECOLORW cc{};
    cc.lStructSize = sizeof(cc);
    cc.hwndOwner = hwnd;
    cc.lpCustColors = customColors;
    cc.rgbResult = ABGRToColorRef(g_config.style.tintColorABGR);
    cc.Flags = CC_FULLOPEN | CC_RGBINIT;

    if (ChooseColorW(&cc)) {
        // Keep a pleasant semi-transparent alpha (0x80 = ~50%)
        g_config.style.tintColorABGR = ColorRefToABGR(cc.rgbResult, 0x80);
        g_config.style.mode = TaskbarMode::Tint;
        SaveConfig(g_config);
        ApplyTaskbarStyle(g_config.style);
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == g_taskbarCreatedMsg && g_taskbarCreatedMsg != 0) {
        // Explorer restarted: re-add tray icon and re-apply taskbar style
        AddTrayIcon(hwnd);
        ApplyTaskbarStyle(g_config.style);
        return 0;
    }

    switch (msg) {
        case WM_CREATE:
            AddTrayIcon(hwnd);
            ApplyTaskbarStyle(g_config.style);
            SetTimer(hwnd, TIMER_REAPPLY, kReapplyIntervalMs, nullptr);
            return 0;

        case WM_TIMER:
            if (wParam == TIMER_REAPPLY) {
                ApplyTaskbarStyle(g_config.style);
            }
            return 0;

        case WM_TRAYICON:
            if (lParam == WM_RBUTTONUP || lParam == WM_LBUTTONUP || lParam == WM_CONTEXTMENU) {
                ShowContextMenu(hwnd);
            }
            return 0;

        case WM_COMMAND: {
            UINT id = LOWORD(wParam);
            switch (id) {
                case IDM_MODE_NORMAL:
                    g_config.style.mode = TaskbarMode::Normal;
                    SaveConfig(g_config);
                    ApplyTaskbarStyle(g_config.style);
                    break;
                case IDM_MODE_CLEAR:
                    g_config.style.mode = TaskbarMode::Clear;
                    SaveConfig(g_config);
                    ApplyTaskbarStyle(g_config.style);
                    break;
                case IDM_MODE_BLUR:
                    g_config.style.mode = TaskbarMode::Blur;
                    SaveConfig(g_config);
                    ApplyTaskbarStyle(g_config.style);
                    break;
                case IDM_MODE_ACRYLIC:
                    g_config.style.mode = TaskbarMode::Acrylic;
                    SaveConfig(g_config);
                    ApplyTaskbarStyle(g_config.style);
                    break;
                case IDM_MODE_TINT:
                    g_config.style.mode = TaskbarMode::Tint;
                    SaveConfig(g_config);
                    ApplyTaskbarStyle(g_config.style);
                    break;
                case IDM_PICK_TINT_COLOR:
                    PickTintColor(hwnd);
                    break;
                case IDM_AUTOSTART:
                    SetAutostartEnabled(!IsAutostartEnabled());
                    break;
                case IDM_EXIT:
                    DestroyWindow(hwnd);
                    break;
            }
            return 0;
        }

        case WM_DESTROY:
            KillTimer(hwnd, TIMER_REAPPLY);
            RemoveTrayIcon();
            ResetTaskbarStyle();
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

} // namespace

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int) {
    HANDLE mutex = CreateMutexW(nullptr, TRUE, kMutexName);
    if (mutex && GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(mutex);
        return 0;
    }

    g_config = LoadConfig();
    g_taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");

    WNDCLASSW wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = kWindowClass;
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0,
        kWindowClass,
        L"EditBar",
        0,
        0, 0, 0, 0,
        HWND_MESSAGE,
        nullptr,
        hInstance,
        nullptr);

    if (!hwnd) {
        if (mutex) CloseHandle(mutex);
        return 1;
    }

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (mutex) CloseHandle(mutex);
    return 0;
}
