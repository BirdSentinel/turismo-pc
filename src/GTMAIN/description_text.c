/* Text layout for the Western releases. */
#if defined(VERSION_US) || defined(VERSION_EU)

extern int g_gtmain_eu_language_index;
extern unsigned short g_gtmain_license_desc_b_offsets[];

void font_set_face(int arg0);
int font_string_width(int font, char *s);
int font_print_string(int arg0, int arg1, int arg2, int arg3);

int draw_description_text(int id, int draw, int y, int ot)
{
    unsigned char *p = (unsigned char *)g_gtmain_license_desc_b_offsets + g_gtmain_license_desc_b_offsets[id];
    unsigned char *line;
    int row;
    int nlines;
    int nwords;
    int first;
    int end;
    int word;
    int used;
    int indent;
    int width;
    int pos;
    int gaps;
    int next;
    char *s;

    nlines = *p++;
    p++;
    if (draw) {
        line = p + 1;
        font_set_face(2);
        font_print_string(ot, (288 - font_string_width(2, (char *)line)) / 2 + 16, y + 2, (int)line);
        font_set_face(1);
        y += 24;
    }
    p = p + *p + 1;
    indent = (*(unsigned char *)&g_gtmain_eu_language_index != 3) << 3;
    for (row = 0; row < nlines; row++) {
        nwords = *p++;
        for (first = 0; first < nwords; first = end) {
            line = p;
            used = indent;
            for (end = first; end < nwords; end++) {
                width = font_string_width(1, (char *)p + 1);
                if (end != first)
                    width += 4;
                next = used + width;
                if (next > 288)
                    break;
                p = p + *p + 1;
                used = next;
            }
            if (draw) {
                used = 288 - used;
                gaps = end - first - 1;
                if (gaps == 0)
                    gaps = 1;
                pos = indent + 16;
                for (word = first; word < end; word++) {
                    s = (char *)line + 1;
                    width = font_string_width(1, s);
                    font_print_string(ot, pos, y, (int)s);
                    line = line + *line + 1;
                    pos += width + 4;
                    if (end != nwords)
                        pos += -(used * (word - first) / gaps) + used * (word - first + 1) / gaps;
                }
                y += 12;
            }
            indent = 0;
        }
    }
    return nlines + 2;
}

#endif
