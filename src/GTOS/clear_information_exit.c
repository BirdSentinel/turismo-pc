#include "clear_information.h"

#include "texture_sprite.h"

void arcade_xa_start();
int clear_information_draw(int, int, int, int, int);
extern char g_opt_title_str[];

static int clear_information_exit(void)
{
    arcade_xa_start();
    return -1;
}

void *k_gtos_clear_info_screen_desc[7] = {
    (void *)0x200,
    (void *)g_opt_title_str,
    (void *)clear_information_update,
    (void *)clear_information_draw,
    (void *)clear_information_enter,
    (void *)clear_information_exit,
    (void *)0x11,
};

char g_gtos_analog_calib_axis_mode = 3;

#if defined(VERSION_US) || defined(VERSION_EU)
TextureSprite k_gtos_ctrl_button_sprites[33] = {
    { 25, 0, 0x7da447e0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7da547f0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7da657e0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7da757f0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7de467e0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7de567f0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7de677e0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7de77c00u, 32, 16, 0x00100020u },
    { 25, 0, 0x7e247c20u, 32, 16, 0x00100020u },
    { 25, 0, 0x7e257c40u, 32, 16, 0x00100020u },
    { 25, 0, 0x7e267f60u, 32, 16, 0x00100020u },
    { 25, 0, 0x7e277f80u, 32, 16, 0x00100020u },
    { 25, 0, 0x7e647fa0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7e657fc0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7e6687e0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7e678c00u, 32, 16, 0x00100020u },
    { 25, 0, 0x7ea48c20u, 32, 16, 0x00100020u },
    { 25, 0, 0x7ea58c40u, 32, 16, 0x00100020u },
    { 25, 0, 0x7ea68f60u, 16, 16, 0x00100010u },
    { 25, 0, 0x7ea78f70u, 16, 16, 0x00100010u },
    { 25, 0, 0x7ee48f80u, 16, 16, 0x00100010u },
    { 25, 0, 0x7ee58f90u, 16, 16, 0x00100010u },
    { 25, 0, 0x7ee68fa0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7ee78fb0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7f248fc0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7f259c00u, 64, 40, 0x00280040u },
    { 25, 0, 0x7f269f40u, 64, 40, 0x00280040u },
    { 25, 0, 0x7f279f80u, 64, 40, 0x00280040u },
    { 25, 0, 0x7f6497e0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7f659fc0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7f66a7e0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7f67afc0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7fa4b7e0u, 12, 12, 0x000c000cu },
};

char k_gtos_analog_gauge_cursor_sprite[16] = {
    0x19, 0x00, 0x00, 0x00, 0xf8, 0x27, 0xa5, 0x7f,
    0x08, 0x00, 0x06, 0x00, 0x08, 0x00, 0x06, 0x00,
};
#else
TextureSprite k_gtos_ctrl_button_sprites[33] = {
    { 25, 0, 0x7d2620e0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7d2720f0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7d6430e0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7d6530f0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7d6640e0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7d6740f0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7da450e0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7da55500u, 32, 16, 0x00100020u },
    { 25, 0, 0x7da65520u, 32, 16, 0x00100020u },
    { 25, 0, 0x7da75540u, 32, 16, 0x00100020u },
    { 25, 0, 0x7de45860u, 32, 16, 0x00100020u },
    { 25, 0, 0x7de55880u, 32, 16, 0x00100020u },
    { 25, 0, 0x7de658a0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7de758c0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7e2460e0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7e256500u, 32, 16, 0x00100020u },
    { 25, 0, 0x7e266520u, 32, 16, 0x00100020u },
    { 25, 0, 0x7e276540u, 32, 16, 0x00100020u },
    { 25, 0, 0x7e646860u, 16, 16, 0x00100010u },
    { 25, 0, 0x7e656870u, 16, 16, 0x00100010u },
    { 25, 0, 0x7e666880u, 16, 16, 0x00100010u },
    { 25, 0, 0x7e676890u, 16, 16, 0x00100010u },
    { 25, 0, 0x7ea468a0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7ea568b0u, 16, 16, 0x00100010u },
    { 25, 0, 0x7ea668c0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7ea77500u, 64, 40, 0x00280040u },
    { 25, 0, 0x7ee47840u, 64, 40, 0x00280040u },
    { 25, 0, 0x7ee57880u, 64, 40, 0x00280040u },
    { 25, 0, 0x7ee670e0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7ee778c0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7f2480e0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7f2588c0u, 32, 16, 0x00100020u },
    { 25, 0, 0x7f2690e0u, 12, 12, 0x000c000cu },
};

char k_gtos_analog_gauge_cursor_sprite[16] = {
    0x19, 0x00, 0x00, 0x00, 0xf8, 0x00, 0x27, 0x7f,
    0x08, 0x00, 0x06, 0x00, 0x08, 0x00, 0x06, 0x00,
};
#endif
