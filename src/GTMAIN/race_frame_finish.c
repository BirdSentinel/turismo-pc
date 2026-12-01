extern char g_gtmain_split_screen_flag;
extern int g_gtmain_active_event_kind;
void upload_license_preview_image();
void ot_draw();

void finish_race_frame(void)
{
    int v1;

    v1 = g_gtmain_split_screen_flag;
    if (v1 != 0) {
        ot_draw(1);
    }
    if (*(unsigned char *)&g_gtmain_active_event_kind == 4) {
        upload_license_preview_image();
    }
}
