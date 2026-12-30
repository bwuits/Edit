#pragma once

#include "taskbar.h"

struct AppConfig {
    TaskbarStyle style;
};

AppConfig LoadConfig();
void SaveConfig(const AppConfig& config);

bool IsAutostartEnabled();
bool SetAutostartEnabled(bool enabled);
