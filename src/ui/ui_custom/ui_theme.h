#pragma once

#ifndef _UI_THEME_H
#define _UI_THEME_H

#include "../ui.h"

// Image themes. THEME_DEFAULT is the design exported from SquareLine Studio;
// other themes swap image sources at runtime (see ui_theme.cpp).
// The selected theme is stored in DeviceConfigV1::theme.
enum UiTheme : uint8_t {
    THEME_DEFAULT = 0,
    THEME_ALT     = 1,
    THEME_COUNT
};

// Switches all themed images to the given theme. Out-of-range values fall
// back to THEME_DEFAULT. Call after ui_init(), and only from the LVGL task
// (or before it starts), because LVGL isn't thread-safe.
void ui_theme_apply(uint8_t theme);

// Returns the theme applied last.
UiTheme ui_theme_get(void);

#endif
