/* Race car specs: builds each car's runtime spec from the car and part database, and reads
   that database's tables and part names. */
#include "game_mode.h"
#include "part_table.h"
#include "record_store.h"
#include "start_kind.h"

extern char g_gtmain_player_car_records[];
extern char g_gtmain_car_specs[];
asm("\t.comm\tg_gtmain_car_param_db_buf, 0x1060\n");
extern char g_gtmain_car_param_db_buf[0x1060];
void build_car_spec_from_parts(char *, void *, char *);

extern char g_gtmain_replay_primary_spec_param;
extern short g_gtmain_player_car_entry;
extern char g_gtmain_p2_car_entry[];
extern char g_gtmain_replay_ghost_car_spec[];
struct CarInfDbHeader *load_carinf_db(int);
void build_opponent_car_specs(char *, int);
void load_arcade_player_car_gtmain(int, char *);
void load_player_car_record(int, int, int);
void load_garage_player_car(int, int, int);

void init_race_car_specs(char *buf, int start_kind, int game_mode, int opponent_table)
{
    int n;
    int i;

    g_gtmain_replay_primary_spec_param = opponent_table;
    load_carinf_db((int)buf);
    build_opponent_car_specs(buf, opponent_table);
    n = 1;
    switch (game_mode) {
    case GAME_MODE_2P_BATTLE:
        switch (start_kind) {
        case START_GTOS:
            load_arcade_player_car_gtmain(0, buf);
            load_arcade_player_car_gtmain(1, buf);
            break;
        case START_GTMENU:
            load_player_car_record(0, (int)&g_gtmain_player_car_entry, (int)buf);
            load_player_car_record(1, (int)g_gtmain_p2_car_entry, (int)buf);
            break;
        }
        n = 2;
        break;
    case GAME_MODE_TIME_TRIAL:
        load_player_car_record(1, (int)g_gtmain_replay_ghost_car_spec, (int)buf);
        n = 2;
    default:
        switch (start_kind) {
        case START_GTOS:
            load_arcade_player_car_gtmain(0, buf);
            break;
        case START_GTMENU:
            load_garage_player_car(0, g_gtmain_garage_record_store.current, (int)buf);
            break;
        }
        break;
    }
    for (i = 0; i < n; i++) {
        build_car_spec_from_parts(g_gtmain_car_specs + i * 386, g_gtmain_player_car_records + i * 96, buf);
    }
}

void rebuild_player_car_spec(void)
{
    build_car_spec_from_parts(g_gtmain_car_specs, g_gtmain_player_car_records, g_gtmain_car_param_db_buf);
}

int car_db_section_ptr(int);
int find_car_index_by_code(int);
int car_name_by_index(int);
int part_info_ptr(int, int, int);
unsigned char *skip_packed_entries();
char *crt_strcpy();
int crt_strcat();

static int car_db_lookup_name_by_index(int id)
{
    char *rows = (char *)car_db_section_ptr(13);
#if defined(VERSION_US) || defined(VERSION_EU)
    return car_name_by_index(find_car_index_by_code((int)(rows + (id * 424 - 424))));
#else
    return car_name_by_index(find_car_index_by_code((int)(rows + (id * 448 - 448))));
#endif
}

int car_db_section_ptr(int table)
{
    struct DbHdr *db = (struct DbHdr *)g_gtmain_car_param_db_buf;

    return (int)((struct Tab *)((char *)db + db->ents[table].off))->data;
}

int car_db_section_count(int table)
{
    struct DbHdr *db = (struct DbHdr *)g_gtmain_car_param_db_buf;

    return ((struct Tab *)((char *)db + db->ents[table].off))->count;
}

/* Copies a part's name into name: the texts its row refers to, each reference a group in
   the high half and an entry in the low half. */
void format_car_part_name(int table, int id, char *name)
{
    struct DbHdr *db = (struct DbHdr *)g_gtmain_car_param_db_buf;
    struct Tab *tab;
    unsigned int *refs;
    unsigned int ref;

    tab = (struct Tab *)((char *)db + db->ents[table].off);
    refs = (unsigned int *)part_info_ptr(table, id, (int)db);
    ref = refs[0];
    crt_strcpy(name, skip_packed_entries(tab->text->groups[ref >> 16], ref & 0xffff) + 1);
    ref = refs[1];
    crt_strcat(name, skip_packed_entries(tab->text->groups[ref >> 16], ref & 0xffff) + 1);
#if !defined(VERSION_US) && !defined(VERSION_EU)
    switch (table) {
    case 15:
    case 17:
    case 21:
    case 28:
        return;
    }
    ref = refs[2];
    crt_strcat(name, skip_packed_entries(tab->text->groups[ref >> 16], ref & 0xffff) + 1);
#endif
}

void refresh_player_car_spec(void)
{
    build_car_spec_from_parts(g_gtmain_car_specs, g_gtmain_player_car_records, g_gtmain_car_param_db_buf);
}
#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tget_part_name\nget_part_name = format_car_part_name\n");
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tget_part_count\nget_part_count = car_db_section_count\n");
#endif
asm("\t.globl\tget_car_name_stub\nget_car_name_stub = car_db_lookup_name_by_index\n");
#ifdef VERSION_US
asm("\t.globl\tpart_count_stub_us\npart_count_stub_us = car_db_section_count\n");
#endif
#ifdef VERSION_EU
asm("\t.globl\tpart_count_stub_eu\npart_count_stub_eu = car_db_section_count\n");
#endif
