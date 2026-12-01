typedef struct {
    int f0, f4, f8, fc;
} NumberSprite;
extern NumberSprite g_gtmain_frontend_icon_sprites[];
extern int fixed_number_text_width(int, char *);
extern void draw_fixed_number_text(void *, int, int, unsigned char *, int);
extern void *add_sprite_prim(unsigned int *, unsigned int, unsigned int, unsigned int, unsigned int);
extern void *add_tpage_prim(unsigned int *, unsigned short);

extern void tune_number_sprite_draw();

void tune_value_sprites_draw(unsigned int *ot, int x, int y, int shade, int value, int places, int icon)
{
    char digits[16];
    int color;
    int len;
    int quotient;
    int i;
    int tile;
    int px;
    char *p;
    NumberSprite *s;

    i = shade >> 1;
    color = (i & 0xff) | ((i & 0xff) << 8) | ((i & 0xff) << 16) | 0x1000000;
    while (places < 0) {
        value *= 10;
        places++;
    }
    quotient = value / 10;
    len = 0;
    do {
        int digit = value - quotient * 10;
        value /= 10;
        quotient = value / 10;
        digits[len] = digit;
    } while (value != 0 && ++len < 16);
    switch (icon) {
    case 4:
        px = x;
        tile = 15;
        break;
    case 2:
        px = x - 2;
        tile = 13;
        break;
    case 1:
        px = x;
        tile = 12;
        break;
    case 3:
        px = x - 2;
        tile = 14;
        break;
    case 5:
        px = x;
        tile = 16;
        break;
    case 0:
    default:
        goto draw;
    }
    s = &g_gtmain_frontend_icon_sprites[tile];
    add_sprite_prim(ot, (px & 0xffff) | (y << 16), s->fc, s->f8, color);
    x -= 10;
draw:
    i = 0;
    if (i <= len) {
        p = digits;
        do {
            tune_number_sprite_draw(ot, x, y, *p, color);
            x -= 14;
            places--;
            if (places == 0) {
                tune_number_sprite_draw(ot, x + 4, y, 10, color);
                x -= 6;
                if (i == len) {
                    tune_number_sprite_draw(ot, x, y, 0, color);
                    x -= 14;
                }
            }
            p++;
        } while (++i <= len);
    }
    while (places > 0) {
        tune_number_sprite_draw(ot, x, y, 0, color);
        x -= 14;
        places--;
        if (places == 0) {
            tune_number_sprite_draw(ot, x + 4, y, 10, color);
            x -= 6;
            tune_number_sprite_draw(ot, x, y, 0, color);
            x -= 14;
        }
    }
    add_tpage_prim(ot, 552);
}

void tune_value_text_draw(unsigned int *ot, int x, int y, int value, int places, int icon, unsigned char shade, int align)
{
    char text[18];
    int color;
    int len, quotient;
    int tile;
    int iconX;
    NumberSprite *sprite;
    unsigned int component = shade;

    text[17] = '\0';
    color = component | (component << 8) | (component << 16) | 0x1000000;
    while (places < 0) {
        value *= 10;
        places++;
    }
    quotient = value / 10;
    len = 0;
    do {
        int biased = value + '0';
        int digit = biased - quotient * 10;
        value /= 10;
        quotient = value / 10;
        places--;
        text[16 - len] = digit;
        if (places == 0) {
            len++;
            text[16 - len] = '.';
        }
    } while (value != 0 && ++len < 16);
    while (places > 0) {
        len++;
        text[16 - len] = '0';
        places--;
        if (places == 0) {
            len++;
            text[16 - len] = '.';
        }
    }
    if (places == 0) {
        len++;
        text[16 - len] = '0';
    }
    if (align == 1) {
        draw_fixed_number_text(ot, x, y, (unsigned char *)&text[16 - len], align);
    } else {
        char *str = &text[16 - len];
        draw_fixed_number_text(ot, x - fixed_number_text_width(align, str), y, (unsigned char *)str, align);
    }
    switch (icon) {
    case 4:
        iconX = x - 4;
        tile = 15;
        break;
    case 2:
        iconX = x - 6;
        tile = 13;
        break;
    case 1:
        iconX = x - 4;
        tile = 12;
        break;
    case 3:
        iconX = x - 6;
        tile = 14;
        break;
    case 5:
        iconX = x - 6;
        tile = 16;
        break;
    case 0:
    default:
        goto done;
    }
    sprite = &g_gtmain_frontend_icon_sprites[tile];
    add_sprite_prim(ot, (unsigned short)iconX | (y << 16), sprite->fc, sprite->f8, color);
done:
    add_tpage_prim(ot, 552);
}
