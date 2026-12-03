#include "ui_theme.h"
#include <Arduino.h>

///////////////////// THEME IMAGES ////////////////////
// THEME_ALT images live in the SquareLine project as extra assets named
// "<DefaultName>Alt.png". SquareLine exports every asset and declares it in
// ui.h, so to add one: add the PNG to SquareLine, export, and set it as the
// `alt` image of the matching entry in themedImages below.
//
// Size rules:
//   - lv_img objects here use LV_SIZE_CONTENT, so they resize to the new image
//     (staying centered), but their parent still clips them.
//   - lv_imgbtn objects have a fixed size in SquareLine and crop any image
//     bigger than that, so their alt image must match the object size.

///////////////////// THEMED OBJECTS ////////////////////

enum ImgKind : uint8_t { IMG, IMGBTN };

struct ThemedImage {
    lv_obj_t** obj;           // SquareLine object, created by ui_init()
    ImgKind kind;             // lv_img or lv_imgbtn (released state)
    const lv_img_dsc_t* alt;  // THEME_ALT image, nullptr = keep the default
};

// Every image object in the UI. The default image of each entry is read from
// the object itself on first use, so the default theme always matches the
// SquareLine export and only the THEME_ALT images are listed here.
//
// Navigation buttons (Next / Previous / Enter) have no alt image yet: the alt
// PNGs are 73x33 (a 57x17 button plus a soft shadow: 8 px left/right, 4 px
// above, 12 px below), but the buttons are fixed at 57x19 inside 21 px tall
// button bars, so they would be cropped and shifted. Make the alt PNGs 57x17,
// or resize the buttons and button bars in SquareLine, then fill these in:
//   ui_img_nextbuttonactivealt_png, ui_img_previousbuttonactivealt_png,
//   ui_img_enterbuttonactivealt_png
static const ThemedImage themedImages[] = {
    // Loading screen
    { &ui_LoadingScreenBg,                    IMG,    nullptr },
    { &ui_LoadingBox1,                        IMG,    nullptr },
    { &ui_LoadingBox2,                        IMG,    nullptr },
    { &ui_LoadingBox3,                        IMG,    nullptr },
    { &ui_LoadingScreenInitialSetupImage,     IMG,    &ui_img_datetimesettingsalt_png },
    { &ui_LoadingScreenInitialWifiSetupImage, IMG,    &ui_img_initialnetworksettingalt_png },

    // Temperature / humidity screen
    { &ui_TempHumScreenBg,                    IMG,    &ui_img_default_screenalt_png },
    { &ui_TempHumScreenMainAppImg,            IMG,    &ui_img_temphummainframealt_png },
    { &ui_TempHumDateTimeTab,                 IMG,    &ui_img_datetimetabinactivealt_png },
    { &ui_TempHumHomeTab,                     IMG,    &ui_img_hometabactivealt_png },
    { &ui_TempHumSettingsTab,                 IMG,    &ui_img_settingstabinactivealt_png },
    { &ui_TempHumNextButton,                  IMGBTN, nullptr },  // see note above

    // Date / time screen
    { &ui_DateTimeScreenBg,                   IMG,    &ui_img_default_screenalt_png },
    { &ui_DateTimeScreenMainAppImg,           IMG,    &ui_img_datetimescreenmainframealt_png },
    { &ui_DateTimeScreenHomeTab,              IMG,    &ui_img_hometabinactivealt_png },
    { &ui_DateTimeScreenSettingsTab,          IMG,    &ui_img_settingstabinactivealt_png },
    { &ui_DateTimeScreenDateTimeTab,          IMG,    &ui_img_datetimetabactivealt_png },
    { &ui_DateTimeScreenNextButton,           IMGBTN, nullptr },  // see note above
    { &ui_DateTimeScreenPreviousButton,       IMGBTN, nullptr },  // see note above
    { &ui_MinuteArrow,                        IMG,    nullptr },
    { &ui_HourArrow,                          IMG,    nullptr },

    // Settings screen
    { &ui_SettingsScreenBg,                   IMG,    &ui_img_default_screenalt_png },
    { &ui_NetworkIcon,                        IMGBTN, &ui_img_networkiconalt_png },
    { &ui_AppearanceIcon,                     IMGBTN, &ui_img_appearenceiconalt_png },
    { &ui_DateTimeIcon,                       IMGBTN, &ui_img_datetimeiconalt_png },
    { &ui_SettingScreenNextButton,            IMGBTN, nullptr },  // see note above
    { &ui_SettingScreenEnterButton,           IMGBTN, nullptr },  // see note above
    { &ui_SettingsScreenPreviousButton,       IMGBTN, nullptr },  // see note above
    { &ui_SettingsScreenDateTimeSetupImage,   IMG,    &ui_img_datetimesettingsalt_png },
};

static constexpr size_t THEMED_IMAGE_COUNT = sizeof(themedImages) / sizeof(themedImages[0]);

// Default (SquareLine) image of each entry, captured before the first change.
// Note: if a screen is ever set to be destroyed on unload in SquareLine, its
// objects get recreated with the default images and the theme must be
// re-applied after the screen loads.
static const void* defaultSrc[THEMED_IMAGE_COUNT];
static bool defaultsCaptured = false;
static UiTheme currentTheme = THEME_DEFAULT;

///////////////////// FUNCTIONS IMPLEMENTATION ////////////////////

static const void* getSrc(const ThemedImage& t)
{
    return t.kind == IMGBTN ? lv_imgbtn_get_src_middle(*t.obj, LV_IMGBTN_STATE_RELEASED)
                            : lv_img_get_src(*t.obj);
}

static void setSrc(const ThemedImage& t, const void* src)
{
    if (t.kind == IMGBTN) lv_imgbtn_set_src(*t.obj, LV_IMGBTN_STATE_RELEASED, NULL, src, NULL);
    else                  lv_img_set_src(*t.obj, src);
}

static void captureDefaults(void)
{
    for (size_t i = 0; i < THEMED_IMAGE_COUNT; i++) {
        defaultSrc[i] = *themedImages[i].obj ? getSrc(themedImages[i]) : nullptr;
    }
    defaultsCaptured = true;
}

void ui_theme_apply(uint8_t theme)
{
    if (theme >= THEME_COUNT) {
        Serial1.printf("Unknown UI theme %u, using default\n", (unsigned)theme);
        theme = THEME_DEFAULT;
    }

    if (!defaultsCaptured) captureDefaults();

    for (size_t i = 0; i < THEMED_IMAGE_COUNT; i++) {
        const ThemedImage& t = themedImages[i];
        if (!*t.obj || !defaultSrc[i]) continue;  // screen not created

        const void* src = (theme == THEME_ALT && t.alt) ? t.alt : defaultSrc[i];
        if (getSrc(t) != src) setSrc(t, src);     // skip needless redraws
    }

    currentTheme = (UiTheme)theme;
    Serial1.printf("UI theme applied: %s\n", currentTheme == THEME_ALT ? "alternative" : "default");
}

UiTheme ui_theme_get(void)
{
    return currentTheme;
}
