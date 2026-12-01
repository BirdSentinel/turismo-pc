#include "pad_config.h"

const char g_mode_hdr_gt[16] = "GRAN TURISMO";
const char g_mode_hdr_arcade[8] = "ARCADE";
const char g_gtos_mode_s_4[8] = "LICENSE";
const char g_gtos_mode_s_3[16] = "CHAMPIONSHIP";
const char g_gtos_mode_s_2[12] = "2P BATTLE";
const char g_gtos_mode_s_1[12] = "TIME TRIAL";
const char g_gtos_mode_s_0[12] = "SINGLE RACE";

#if defined(VERSION_US)
char *k_gtos_game_mode_header_table[3] = {
    (char *)g_mode_hdr_arcade, (char *)g_mode_hdr_arcade, (char *)g_mode_hdr_gt,
};
char *g_gtos_replay_event_mode_strs_us[6] = {
    (char *)g_gtos_mode_s_0, (char *)g_gtos_mode_s_1, (char *)g_gtos_mode_s_2,
    (char *)g_gtos_mode_s_3, (char *)g_gtos_mode_s_4, (char *)g_gtos_mode_s_3,
};
struct PadBindings k_gtos_default_digital_ctrl_cfg = { { 0x0a, 0x0b, 0x07, 0x0e, 0x0f, 0x0c, 0x09, 0x08, 0x0d } };
struct AnalogPadConfig k_gtos_default_analog_ctrl_cfg = { { { 0x0a, 0x0b, 0x10, 0x11, 0x12, 0x0c, 0x04, 0x06, 0x0d } }, { (char)0x80, 0x08, 0x40, 0x10, (char)0xc0, 0x10, (char)0xc0 } };
struct NegconConfig k_gtos_default_negcon_ctrl_cfg = { { { 0x0a, 0x0b, 0x12, 0x0e, 0x0f, 0x0c, 0x09, 0x08, 0x0d } }, { 0x00, (char)0xff, 0x00, (char)0xff, 0x0e, 0x0f } };
#elif defined(VERSION_EU)
char *k_gtos_game_mode_header_table[3] = {
    (char *)g_mode_hdr_arcade, (char *)g_mode_hdr_arcade, (char *)g_mode_hdr_gt,
};
char *g_gtos_replay_event_mode_strs_eu[6] = {
    (char *)g_gtos_mode_s_0, (char *)g_gtos_mode_s_1, (char *)g_gtos_mode_s_2,
    (char *)g_gtos_mode_s_3, (char *)g_gtos_mode_s_4, (char *)g_gtos_mode_s_3,
};
struct PadBindings k_gtos_default_digital_ctrl_cfg = { { 0x0a, 0x0b, 0x07, 0x0e, 0x0f, 0x0c, 0x09, 0x08, 0x0d } };
struct AnalogPadConfig k_gtos_default_analog_ctrl_cfg = { { { 0x0a, 0x0b, 0x10, 0x11, 0x12, 0x0c, 0x04, 0x06, 0x0d } }, { (char)0x80, 0x08, 0x40, 0x10, (char)0xc0, 0x10, (char)0xc0 } };
struct NegconConfig k_gtos_default_negcon_ctrl_cfg = { { { 0x0a, 0x0b, 0x12, 0x0e, 0x0f, 0x0c, 0x09, 0x08, 0x0d } }, { 0x00, (char)0xff, 0x00, (char)0xff, 0x0e, 0x0f } };
#else
struct PadBindings k_gtos_default_digital_ctrl_cfg = { { 0x0a, 0x0b, 0x07, 0x0e, 0x0f, 0x0c, 0x09, 0x08, 0x0d } };
struct AnalogPadConfig k_gtos_default_analog_ctrl_cfg = { { { 0x0a, 0x0b, 0x10, 0x11, 0x12, 0x0c, 0x04, 0x06, 0x0d } }, { (char)0x80, 0x08, 0x40, 0x10, (char)0xc0, 0x10, (char)0xc0 } };
struct NegconConfig k_gtos_default_negcon_ctrl_cfg = { { { 0x0a, 0x0b, 0x12, 0x0e, 0x0f, 0x0c, 0x09, 0x08, 0x0d } }, { 0x00, (char)0xff, 0x00, (char)0xff, 0x0e, 0x0f } };
char *k_gtos_game_mode_header_table[3] = {
    (char *)g_mode_hdr_arcade, (char *)g_mode_hdr_arcade, (char *)g_mode_hdr_gt,
};
char *k_gtos_replay_run_mode_table[6] = {
    (char *)g_gtos_mode_s_0, (char *)g_gtos_mode_s_1, (char *)g_gtos_mode_s_2,
    (char *)g_gtos_mode_s_3, (char *)g_gtos_mode_s_4, (char *)g_gtos_mode_s_3,
};
#endif
