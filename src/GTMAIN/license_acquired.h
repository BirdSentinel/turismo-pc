#ifndef LICENSE_ACQUIRED_H
#define LICENSE_ACQUIRED_H

/* The licence-acquired screen's state, kept in g_gtmain_quick_menu_state while it runs. */
struct LicenseAcquiredState {
    char lead_gap[6];
    char license;               /* row of license_acquired_titles: B, A, IA */
    char after_license_gap[2];
    char show_image;
    unsigned char flags;        /* bit 0: licence award screen next; bit 2: machine-get screen next */
    char before_timer_gap[29];
    unsigned short timer;
    char after_timer_gap[2];
    /* The next two are g_gtmain_title_anim_blink_parity and g_gtmain_title_anim_countdown,
       which step_title_animation steps each frame. */
    unsigned char title_anim_blink_parity;  /* column of license_acquired_title_palettes */
    char after_blink_parity_align;
    short title_anim_countdown;
    char before_spin_object_gap[12];
    char spin_object[22];
};

#endif
