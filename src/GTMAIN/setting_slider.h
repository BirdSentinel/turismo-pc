/* The tune screen's setting sliders: one adjustable value per row, in a scrolling list. */
#ifndef GTMAIN_SETTING_SLIDER_H
#define GTMAIN_SETTING_SLIDER_H

/* One setting: its label, range and value, the value's decimal places, and the
   value shown as value - base. */
typedef struct {
    const char *label;
    short min, max, value;
    char precision;
    unsigned char flags; /* high nibble: the value's unit icon */
    short base;
} SettingSlider;

/* SettingSliderList.scroll_dir: the window's slide toward its new first row. */
enum SliderScroll {
    SLIDER_SCROLL_NONE = 0,
    SLIDER_SCROLL_FORWARD = 3, /* to later rows */
    SLIDER_SCROLL_BACK = 4     /* to earlier rows */
};

typedef struct {
    signed char count;
    signed char cursor;
    signed char after_cursor_padding[2];
    SettingSlider *items;
    signed char visible;      /* rows shown at once */
    signed char prev_cursor;
    signed char scroll_dir;
    signed char scroll_timer; /* frames of the slide left, from 8 */
} SettingSliderList;

#endif
