#include "taskbar.h"
#include <vector>

namespace {

enum ACCENT_STATE {
    ACCENT_DISABLED = 0,
    ACCENT_ENABLE_GRADIENT = 1,
    ACCENT_ENABLE_TRANSPARENTGRADIENT = 2,
    ACCENT_ENABLE_BLURBEHIND = 3,
    ACCENT_ENABLE_ACRYLICBLURBEHIND = 4,
    ACCENT_ENABLE_HOSTBACKDROP = 5,
    ACCENT_INVALID_STATE = 6
};

struct ACCENT_POLICY {
    ACCENT_STATE AccentState;
    DWORD AccentFlags;
    DWORD GradientColor; // ABGR
    DWORD AnimationId;
};

enum WINDOWCOMPOSITIONATTRIB {
    WCA_ACCENT_POLICY = 19
};

struct WINDOWCOMPOSITIONATTRIBDATA {
    WINDOWCOMPOSITIONATTRIB Attrib;
    PVOID pvData;
    SIZE_T cbData;
};

using SetWindowCompositionAttributeFn = BOOL(WINAPI*)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);

SetWindowCompositionAttributeFn GetSetWindowCompositionAttribute() {
    static SetWindowCompositionAttributeFn fn = []() -> SetWindowCompositionAttributeFn {
        HMODULE hUser = GetModuleHandleW(L"user32.dll");
        if (!hUser) return nullptr;
        return reinterpret_cast<SetWindowCompositionAttributeFn>(
            GetProcAddress(hUser, "SetWindowCompositionAttribute"));
    }();
    return fn;
}

void ApplyPolicyToWindow(HWND hwnd, const ACCENT_POLICY& policy) {
    auto setWCA = GetSetWindowCompositionAttribute();
    if (!setWCA || !hwnd || !IsWindow(hwnd)) return;

    ACCENT_POLICY copy = policy;
    WINDOWCOMPOSITIONATTRIBDATA data{};
    data.Attrib = WCA_ACCENT_POLICY;
    data.pvData = &copy;
    data.cbData = sizeof(copy);
    setWCA(hwnd, &data);
}

BOOL CALLBACK EnumTaskbarProc(HWND hwnd, LPARAM lParam) {
    wchar_t className[64] = {};
    if (GetClassNameW(hwnd, className, 64) > 0) {
        if (wcscmp(className, L"Shell_TrayWnd") == 0 ||
            wcscmp(className, L"Shell_SecondaryTrayWnd") == 0) {
            auto* list = reinterpret_cast<std::vector<HWND>*>(lParam);
            list->push_back(hwnd);
        }
    }
    return TRUE;
}

std::vector<HWND> FindAllTaskbars() {
    std::vector<HWND> taskbars;
    EnumWindows(EnumTaskbarProc, reinterpret_cast<LPARAM>(&taskbars));
    return taskbars;
}

ACCENT_POLICY BuildPolicy(const TaskbarStyle& style) {
    ACCENT_POLICY policy{};
    policy.AccentFlags = 2; // Draw all borders flag commonly used for taskbar
    policy.AnimationId = 0;

    switch (style.mode) {
        case TaskbarMode::Normal:
            policy.AccentState = ACCENT_DISABLED;
            policy.AccentFlags = 0;
            policy.GradientColor = 0;
            break;
        case TaskbarMode::Clear:
            policy.AccentState = ACCENT_ENABLE_TRANSPARENTGRADIENT;
            policy.GradientColor = 0x00000000;
            break;
        case TaskbarMode::Blur:
            policy.AccentState = ACCENT_ENABLE_BLURBEHIND;
            policy.GradientColor = 0x01000000;
            break;
        case TaskbarMode::Acrylic:
            policy.AccentState = ACCENT_ENABLE_ACRYLICBLURBEHIND;
            // Acrylic requires non-zero alpha in GradientColor on Windows 10/11
            policy.GradientColor = (style.tintColorABGR & 0x00FFFFFF) | 0x40000000;
            break;
        case TaskbarMode::Tint:
            policy.AccentState = ACCENT_ENABLE_TRANSPARENTGRADIENT;
            policy.GradientColor = style.tintColorABGR;
            break;
    }

    return policy;
}

} // namespace

void ApplyTaskbarStyle(const TaskbarStyle& style) {
    ACCENT_POLICY policy = BuildPolicy(style);
    for (HWND hwnd : FindAllTaskbars()) {
        ApplyPolicyToWindow(hwnd, policy);
    }
}

void ResetTaskbarStyle() {
    TaskbarStyle normal{};
    normal.mode = TaskbarMode::Normal;
    ApplyTaskbarStyle(normal);
}
