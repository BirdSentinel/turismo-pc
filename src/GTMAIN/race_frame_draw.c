typedef struct {
    char lead_padding[0x10];
    short value;
} ScenarioEntry;

typedef struct {
    char lead_padding[0xb4];
    ScenarioEntry *entry;
    char tail_padding[0x5c];
} ScenarioRecord;

typedef struct {
    char lead_padding[0x26];
    char ready;
} ScenarioSetupState;

extern int g_gtmain_scenario_setup_ptr;
extern char g_gtmain_split_screen_flag;
extern char g_gtmain_p1_camera_state[];
extern int g_gtmain_active_camera_ptr;

struct RaceCamera *camera_leading_car_preview(void);
void draw_race_overlay(int);
void draw_race_viewport(int);
void ot_clear_pool(int);
int prim_buf_select(int);
void ot_draw(int);
void DrawSync(int);

void draw_race_frame(void)
{
    int ready = 0;
    ScenarioRecord *scenario;

    switch (g_gtmain_split_screen_flag) {
    case 0:
        g_gtmain_active_camera_ptr = (int)camera_leading_car_preview();
        draw_race_viewport(0);
        draw_race_overlay(0);
        break;
    case 1:
        scenario = (ScenarioRecord *)g_gtmain_p1_camera_state + 1;
        g_gtmain_active_camera_ptr = (int)scenario;
        draw_race_viewport(1);
        draw_race_overlay(1);
        DrawSync(0);
        ot_draw(0);
        ot_clear_pool(1);
        prim_buf_select(1);
        scenario--;
        g_gtmain_active_camera_ptr = (int)scenario;
        draw_race_viewport(2);
        ready = 1;
        break;
    case 2:
        DrawSync(0);
        ot_clear_pool(1);
        prim_buf_select(1);
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_active_camera_ptr = (int)camera_leading_car_preview();
        draw_race_viewport(0);
        draw_race_overlay(0);
        ready = 1;
#else
        scenario = (ScenarioRecord *)camera_leading_car_preview();
        g_gtmain_active_camera_ptr = (int)scenario;
        draw_race_viewport(0);
        ready = 1;
        draw_race_overlay(scenario->entry->value);
#endif
        break;
    }
    ((ScenarioSetupState *)g_gtmain_scenario_setup_ptr)->ready = ready;
}
