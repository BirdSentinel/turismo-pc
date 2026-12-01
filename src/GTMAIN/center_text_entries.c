#include "race_labels.h"

int font_string_width(int, char *);

void center_text_entries(int font, struct RaceResultLabel *entries)
{
    int i;
    const char *text;
    int width;

    i = 0;
    while ((text = entries[i].text) != 0) {
        width = font_string_width(font, (char *)text);
        entries[i].width = width;
        entries[i].x = (320 - width) / 2;
        i++;
    }
}
