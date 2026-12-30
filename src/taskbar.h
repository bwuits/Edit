#pragma once

#include <windows.h>
#include <cstdint>

enum class TaskbarMode : int {
    Normal = 0,
    Clear = 1,
    Blur = 2,
    Acrylic = 3,
    Tint = 4
};

struct TaskbarStyle {
    TaskbarMode mode = TaskbarMode::Clear;
    // ABGR format expected by SetWindowCompositionAttribute (GradientColor)
    uint32_t tintColorABGR = 0x80202020; // Semi-transparent dark gray by default
};

// Applies the chosen style to the primary taskbar and all secondary taskbars.
void ApplyTaskbarStyle(const TaskbarStyle& style);

// Restores all taskbars back to default Windows appearance.
void ResetTaskbarStyle();
