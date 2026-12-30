#include "config.h"
#include <windows.h>
#include <shlobj.h>
#include <string>

namespace {

constexpr wchar_t kRunKeyPath[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
constexpr wchar_t kAppRegName[] = L"EditBar";

std::wstring GetConfigPath() {
    wchar_t appData[MAX_PATH] = {};
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, 0, appData))) {
        std::wstring dir = std::wstring(appData) + L"\\EditBar";
        CreateDirectoryW(dir.c_str(), nullptr);
        return dir + L"\\config.ini";
    }
    return L"config.ini";
}

} // namespace

AppConfig LoadConfig() {
    AppConfig cfg{};
    std::wstring path = GetConfigPath();

    int mode = GetPrivateProfileIntW(L"Taskbar", L"Mode", static_cast<int>(TaskbarMode::Clear), path.c_str());
    if (mode < static_cast<int>(TaskbarMode::Normal) || mode > static_cast<int>(TaskbarMode::Tint)) {
        mode = static_cast<int>(TaskbarMode::Clear);
    }
    cfg.style.mode = static_cast<TaskbarMode>(mode);

    wchar_t colorBuf[32] = {};
    GetPrivateProfileStringW(L"Taskbar", L"TintColorABGR", L"80202020", colorBuf, 32, path.c_str());
    cfg.style.tintColorABGR = static_cast<uint32_t>(wcstoul(colorBuf, nullptr, 16));

    return cfg;
}

void SaveConfig(const AppConfig& config) {
    std::wstring path = GetConfigPath();

    wchar_t modeBuf[16] = {};
    wsprintfW(modeBuf, L"%d", static_cast<int>(config.style.mode));
    WritePrivateProfileStringW(L"Taskbar", L"Mode", modeBuf, path.c_str());

    wchar_t colorBuf[16] = {};
    wsprintfW(colorBuf, L"%08X", config.style.tintColorABGR);
    WritePrivateProfileStringW(L"Taskbar", L"TintColorABGR", colorBuf, path.c_str());
}

bool IsAutostartEnabled() {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kRunKeyPath, 0, KEY_READ, &hKey) != ERROR_SUCCESS) {
        return false;
    }
    DWORD type = 0;
    DWORD size = 0;
    LONG res = RegQueryValueExW(hKey, kAppRegName, nullptr, &type, nullptr, &size);
    RegCloseKey(hKey);
    return (res == ERROR_SUCCESS && type == REG_SZ && size > 0);
}

bool SetAutostartEnabled(bool enabled) {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kRunKeyPath, 0, KEY_SET_VALUE, &hKey) != ERROR_SUCCESS) {
        return false;
    }

    LONG res = ERROR_SUCCESS;
    if (enabled) {
        wchar_t exePath[MAX_PATH] = {};
        DWORD len = GetModuleFileNameW(nullptr, exePath, MAX_PATH);
        if (len == 0) {
            RegCloseKey(hKey);
            return false;
        }
        std::wstring value = L"\"" + std::wstring(exePath) + L"\"";
        res = RegSetValueExW(
            hKey,
            kAppRegName,
            0,
            REG_SZ,
            reinterpret_cast<const BYTE*>(value.c_str()),
            static_cast<DWORD>((value.size() + 1) * sizeof(wchar_t)));
    } else {
        res = RegDeleteValueW(hKey, kAppRegName);
        if (res == ERROR_FILE_NOT_FOUND) {
            res = ERROR_SUCCESS;
        }
    }

    RegCloseKey(hKey);
    return (res == ERROR_SUCCESS);
}
