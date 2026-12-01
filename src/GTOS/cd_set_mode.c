#if !defined(VERSION_US) && !defined(VERSION_EU)
short cd_audio_volume = 0x7fff;
unsigned char cd_last_intr = 0;
unsigned char g_gtos_cd_subrequest_state = 0;
unsigned char g_gtos_cd_read_error_flag = 0;
unsigned char g_gtos_cd_drive_ready_state = 4;
unsigned char cd_pending_cmd = 0;
unsigned char disc_check_state = 1;
unsigned char disc_check_result = 0;
static unsigned char s_disc_check_align_unused_a = 0;
static unsigned char s_disc_check_align_unused_b = 0;
static unsigned char s_disc_check_align_unused_c = 0;
unsigned char cd_mode[4] = { 0 };
asm("\t.globl\tg_gtos_cd_last_intr_alias\ng_gtos_cd_last_intr_alias = cd_last_intr\n");
#else
extern unsigned char cd_mode[];
#endif
unsigned char disc_check_track = 0;
static unsigned char s_disc_check_track_unused_a = 0;
static unsigned char s_disc_check_track_unused_b = 0;
static unsigned char s_disc_check_track_unused_c = 0;
unsigned char disc_check_mode = 0;
static unsigned char s_disc_check_mode_unused_a = 0;
static unsigned char s_disc_check_mode_unused_b = 0;
static unsigned char s_disc_check_mode_unused_c = 0;
unsigned char disc_check_loc = 0;
static unsigned char s_disc_check_loc_unused_a = 2;
static unsigned char s_disc_check_loc_unused_b = 0;
static unsigned char s_disc_check_loc_unused_c = 0;
int CdControl();
int VSync();

void cd_set_mode(unsigned char mode)
{
    unsigned char old = cd_mode[0];

    cd_mode[0] = mode;
    if ((old ^ mode) & 0x80) {
        CdControl(0xe, cd_mode, 0);
        VSync(0);
        VSync(3);
    }
}
