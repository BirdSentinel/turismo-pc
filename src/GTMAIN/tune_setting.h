#ifndef TUNE_SETTING_H
#define TUNE_SETTING_H

/* The setup screen's three groups of settings. */
enum TuneCategory {
    TUNE_SUSPENSION,
    TUNE_ENGINE,
    TUNE_AERO
};

/* A setting's load and save routines. */
struct TuneSettingCallbacks {
    void (*read)(void);
    void (*write)(void);
};

/* Each category's first entry in tune_setting_callbacks. */
extern struct TuneSettingCallbacks k_gtmain_setup_suspension_read_cbs[];
extern struct TuneSettingCallbacks k_gtmain_setup_engine_read_cbs[];
extern struct TuneSettingCallbacks k_gtmain_setup_aero_read_cb[];

#endif
