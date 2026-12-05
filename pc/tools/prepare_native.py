"""Prepare selected original C units for the native Win32 BOOT module.

Only standalone assembler storage declarations are removed. Native storage is
explicitly supplied by boot.cpp; executable inline assembly is never discarded.
The original files remain untouched. More complex ports live in handwritten
native implementation files instead of being silently rewritten here.
"""
import hashlib
import json
import pathlib
import re
import struct

ROOT = pathlib.Path(__file__).resolve().parents[2]
BOOT_UNITS = (
    'main init_state_tables default_records gold_silver_entries pad_bindings '
    'shuffle random_order splash splash_update splash_is_done splash_crossfade '
    'splash_page0 splash_page1 splash_tiles splash_fill_black splash_vsync '
    'region_screen cd_load_start'
).split()


def write_changed(path, text):
    if not path.exists() or path.read_text() != text:
        path.write_text(text)


def prepare():
    out = ROOT / 'pc/generated/native'
    out.mkdir(parents=True, exist_ok=True)
    from prepare_credits import prepare_credits
    prepare_credits(out, write_changed)
    # Test oracle: retain the original LZ control flow, replacing only MIPS
    # unaligned word accesses with bytewise native accesses. Complete loads
    # subsume each following LWL merge. Tests pad input by four readable bytes.
    lz=(ROOT/'src/GTOS/lz77_decompress.c').read_text().replace('lz77_decompress','reference_course_lz77_decompress')
    lz=lz.replace('__asm__ volatile("lwr %0, 0(%1)" : "=r"(w) : "r"(src));','w = reference_lz_word(src);')
    lz=lz.replace('__asm__ volatile("lwl %0, 2(%2)" : "=r"(w) : "0"(w), "r"(src));','/* Already loaded all four bytes. */')
    lz=lz.replace('__asm__ volatile("lwr %0, 0(%1)" : "=r"(w) : "r"(copy));','w = reference_lz_word(copy);')
    lz=lz.replace('__asm__ volatile("lwl %0, 3(%2)" : "=r"(w) : "0"(w), "r"(copy));','/* Already loaded all four bytes. */')
    lz=lz.replace('__asm__ volatile("swr %0, 0(%1)\\n\\tswl %0, 3(%1)" : : "r"(w), "r"(dst) : "memory");','dst[0]=(unsigned char)w; dst[1]=(unsigned char)(w>>8); dst[2]=(unsigned char)(w>>16); dst[3]=(unsigned char)(w>>24);')
    if '__asm__' in lz: raise RuntimeError('Unadapted LZ oracle instruction')
    write_changed(out/'reference_course_lz77.c','static unsigned int reference_lz_word(const unsigned char *p) { return (unsigned int)p[0] | ((unsigned int)p[1]<<8) | ((unsigned int)p[2]<<16) | ((unsigned int)p[3]<<24); }\n'+lz)
    wheel_icon=(ROOT/'pc/generated/assets/gtmain_wheel_icon.bin').read_bytes()
    write_changed(out/'wheel_icon.hpp','// Original compressed TIM from authenticated GTMAIN_US.\nconstexpr unsigned char wheel_icon_tim[]={'+','.join(map(str,wheel_icon))+'};\n')
    dyno=(ROOT/'src/GTMENU/compute_dyno_curve.c').read_text()
    dyno=dyno.replace('compute_dyno_curve','native_chart_compute_dyno_curve').replace('eval_engine_curve','curve_eval_i32')
    # Some engines have sixteen points. Do not read a seventeenth RPM after
    # consuming the final point while continuing the peak-power scan.
    dyno=dyno.replace('if (out->rpms[i] == rpm)', 'if (i < out->count && out->rpms[i] == rpm)')
    write_changed(out/'chart_compute_dyno.c',dyno)
    gear=(ROOT/'src/GTMENU/build_gear_chart.c').read_text().replace('__inline__','__inline')
    write_changed(out/'chart_build_gears.c',gear)
    license_times=(ROOT/'src/BOOT/default_records.c').read_text()
    license_times=license_times[license_times.index('int k_boot_default_record_times'):]
    license_times=license_times[:license_times.index('};')+2]
    write_changed(out/'license_default_times.hpp',license_times)
    desc_symbols=['draw_description_text','g_gtmain_eu_language_index','g_gtmain_license_desc_b_offsets','font_set_face','font_string_width','font_print_string']
    write_changed(out/'license_description_text.c',''.join(f'#define {name} native_lic_text_{name}\n' for name in desc_symbols)+(ROOT/'src/GTMAIN/description_text.c').read_text())
    brief_symbols=['license_screen_input','tick_license_cursor_blink','update_license_scroll','play_race_sfx','g_gtmain_p1_pad_pressed','g_gtmain_p1_pad_held','g_gtmain_license_ui_choice','g_gtmain_license_ui_choice_count','g_gtmain_license_ui_phase','g_gtmain_license_desc_scroll_vel','g_gtmain_license_desc_scroll_subpx','g_gtmain_license_desc_scroll_row','g_gtmain_license_desc_scroll_max']
    prefix=''.join(f'#define {name} native_lic_brief_{name}\n' for name in brief_symbols)
    write_changed(out/'license_briefing_input.c',prefix+(ROOT/'src/GTMAIN/license_screen_input.c').read_text())
    scroll=(ROOT/'src/GTMAIN/license_briefing_draw.c').read_text()
    scroll=scroll[scroll.index('void update_license_scroll(void)'):]
    declarations='extern unsigned char g_gtmain_license_ui_phase;\nextern signed char g_gtmain_license_desc_scroll_vel,g_gtmain_license_desc_scroll_subpx,g_gtmain_license_desc_scroll_row;\n#define SCROLL_STEP 12\n'
    write_changed(out/'license_briefing_scroll.c',prefix+declarations+scroll)
    result_symbols=['license_result_init','license_result_update','g_gtmain_quick_menu_state','g_gtmain_loc_string_block','g_gtmain_menu_runner_ptr','g_gtmain_license_session_screen','g_gtmain_license_award_screen','g_gtmain_license_name_entry_screen','machine_get_screen','menu_stack_push','menu_play_sfx_gtmain','step_title_animation','menu_bgm_poll','menu_bgm_play','spin_object_update','pad_info_act_gtos_alias']
    result_symbols+=['license_acquired_init','license_acquired_update','menu_bgm_stop']
    for unit in ['license_result_init','license_result_update','license_acquired_init','license_acquired_update']:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        source=re.sub(r'asm\(.*?\);\s*','',source,flags=re.S)
        source=source.replace('extern char g_gtmain_loc_string_block[];','extern char *g_gtmain_loc_string_block;')
        write_changed(out/f'lic_result_{unit}.c',''.join(f'#define {name} native_lic_result_{name}\n' for name in result_symbols)+source)
    draw_symbols=['license_result_draw','g_gtmain_quick_menu_state','k_gtmain_license_result_medal_palettes','g_gtmain_car_staging_buf_1','g_gtmain_str_press_any_button','menu_pulse_color','draw_license_header','draw_sliding_title','spin_object_draw','font_set_face','font_set_mode','font_set_tint','font_string_width','font_print_string','g_gtmain_title_anim_countdown','menu_palette_color_gtmain']
    draw_symbols+=['license_acquired_draw','license_acquired_titles','license_acquired_title_palettes','g_gtmain_car_staging_buf_2']
    for unit in ['license_result_draw_2','draw_sliding_title','license_acquired_draw']:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        for symbol in ['g_gtmain_quick_menu_state','g_gtmain_str_press_any_button']:source=source.replace('extern char '+symbol+'[];','extern char *'+symbol+';')
        write_changed(out/f'lic_draw_{unit}.c',''.join(f'#define {name} native_lic_draw_{name}\n' for name in draw_symbols)+source)
    record_symbols=['license_store_result','license_group_completion_masks','license_group_ranks','current_license_time_targets','license_result','g_gtmain_license_test_trophy','g_gtmain_active_round_or_license_test','g_gtmain_race_ctrl_state']
    session_symbols=['license_menu_update','license_menu_init','license_menu_car_preview','license_earlier_tests_passed','license_group_test_count','license_group_ranks','g_gtmain_license_session_menu','g_gtmain_menu_runner_ptr','g_gtmain_quick_menu_state','g_gtmain_active_series_or_license_class','g_gtmain_license_records_screen','g_gtmain_menu_exit_screen_desc','memcard_screen','menu_stack_push','menu_play_sfx_gtmain','kanji_enable','draw_car_preview','menu_bgm_poll','menu_bgm_play','menu_bgm_stop','mc_prepare_current_replay_save','scroll_menu_input','scroll_menu_reset_gtmain','scroll_menu_set_selected_gtmain','menu_step_cursor','g_gtmain_license_award_status','g_gtmain_license_current_test_idx','g_gtmain_license_next_test_idx','g_gtmain_license_unlocked_count','g_gtmain_quick_menu_show_car_flag','tim_upload_image','k_gtmain_license_tier_icon_tim']
    session_prefix=''.join(f'#define {name} native_lic_menu_{name}\n' for name in session_symbols)
    for unit in ['license_menu_update','license_passed','scroll_menu_input','scroll_menu_reset','scroll_menu_set_selected','menu_step_cursor']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        code=re.sub(r'__asm__\("\$\d+"\)','',code)
        code=re.sub(r'__asm__\s*\(""[^;]*\);','',code)
        code=re.sub(r'asm\(.*?\);','',code,flags=re.S)
        write_changed(out/f'lic_menu_{unit}.c',session_prefix+code)
    code=(ROOT/'src/GTMAIN/license_menu_draw.c').read_text()
    code=code[code.index('int license_menu_init(void)'):]
    declarations='#include "menu_scroll.h"\nextern struct ScrollMenu g_gtmain_license_session_menu;\nextern signed char g_gtmain_license_award_status,g_gtmain_license_current_test_idx,g_gtmain_license_next_test_idx,g_gtmain_license_unlocked_count,g_gtmain_quick_menu_show_car_flag;\nextern char k_gtmain_license_tier_icon_tim[];\nint license_group_test_count(void),license_earlier_tests_passed(void);\nvoid menu_bgm_stop(void),menu_bgm_play(int),scroll_menu_set_selected_gtmain(struct ScrollMenu*,int);\nvoid tim_upload_image(void*,int,int,int,int,int);\n'
    write_changed(out/'lic_menu_license_menu_init.c',session_prefix+declarations+code)
    view_map={'license_menu_draw':'native_lic_view_draw','draw_license_test_badge':'native_lic_view_badge','k_gtmain_license_tier_icons':'native_lic_view_icons','g_gtmain_license_session_menu':'native_lic_view_menu','g_gtmain_quick_menu_state':'native_lic_view_state','g_gtmain_active_round_or_license_test':'native_lic_view_test','g_gtmain_str_results_title':'native_lic_view_results_title','license_group_ranks':'native_lic_view_ranks','license_test_names':'native_lic_view_names','draw_license_header':'native_lic_view_header','west_label_width':'native_lic_view_label_width','draw_west_label_if_enabled':'native_lic_view_label','draw_full_screen_image':'native_lic_view_background','draw_arrow_left_gtmain':'native_lic_view_arrow_left','draw_arrow_right_gtmain':'native_lic_view_arrow_right','font_set_face':'bmp_font_select','font_set_mode':'font_set_code','font_set_tint':'bmp_font_set_color','font_string_width':'font_string_width_gtos','font_print_string':'bmp_font_draw_string','draw_rect_outline':'add_rect_outline','draw_rect_poly':'add_rect_f4','draw_flat_triangle':'add_poly_f3','menu_gray_color':'pack_gray_rgb','menu_palette_color_gtmain':'native_results_menu_palette_color_gtmain','menu_pulse_channel_gtmain':'menu_pulse_channel','draw_spaced_text':'draw_text_kerned','font_text_width_spaced_gtos_us':'font_text_width_spaced','crt_sprintf_gtos_alias':'sprintf','add_sprite_prim':'add_sprt','add_tpage_prim':'add_draw_mode'}
    original=(ROOT/'src/GTMAIN/license_menu_draw.c').read_text()
    view_source='#include "menu_scroll.h"\nextern struct ScrollMenu g_gtmain_license_session_menu;\n'+original[original.index('struct SessionTierIcon {'):original.index('struct SessionMenuItem')]+original[original.index('struct LicenseBadgeRect {'):original.index('int license_menu_init(void)')]
    view_source=view_source.replace('extern signed char g_gtmain_quick_menu_state[];','extern signed char *g_gtmain_quick_menu_state;').replace('extern const char g_gtmain_str_results_title[];','extern const char *g_gtmain_str_results_title;')
    for unit,code in [('license_menu_draw',view_source)]+[(u,(ROOT/f'src/GTMAIN/{u}.c').read_text()) for u in ['draw_arrow_left','draw_arrow_right','draw_full_screen_image']]:
        code=code.replace('__attribute__((aligned(4)))','')
        code=re.sub(r'asm\(.*?\);','',code,flags=re.S)
        for old,new in view_map.items():code=re.sub(r'\b'+old+r'\b',new,code)
        write_changed(out/f'lic_view_{unit}.c',code)
    badge=(ROOT/'pc/generated/assets/gtmain_license_tier_icon_tim.bin').read_bytes()
    write_changed(out/'license_badges.hpp','constexpr unsigned char license_badges[]={'+','.join(str(x) for x in badge)+'};\n')
    records_map={**view_map}
    for name in ['license_records_update','license_records_draw','draw_license_test_records','draw_record_row','draw_vertical_gradient','license_test_names','west_label_width','draw_west_label_if_enabled','g_gtmain_loc_string_block','g_gtmain_menu_runner_ptr','g_gtmain_records_course_grid_state','g_gtos_frontend_scroll_state','g_gtmain_license_records_group_ptr','k_gtmain_license_tier_icons','menu_bgm_poll','kanji_enable','tab_bar_input','scroll_menu_input','scroll_menu_clamp_window','menu_step_cursor','menu_play_sfx_gtmain','play_sfx_pan_west']:records_map[name]='native_lic_records_'+name
    for unit in ['license_records_update','license_records_draw','draw_license_test_records','tab_bar_input','scroll_menu_input','scroll_menu_clamp_window','menu_step_cursor']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        code=code.replace('__attribute__((aligned(4)))','')
        code=re.sub(r'__asm__\("\$\d+"\)','',code);code=re.sub(r'__asm__\s*\(""[^;]*\);','',code);code=re.sub(r'asm\(.*?\);','',code,flags=re.S)
        if unit=='license_records_draw':
            start=code.index('#define MAKE_PANEL_RECT');end=code.index('#if defined',start)
            code=code[:start]+'static PanelRect make_panel_rect(short x0,short y0,short x1,short y1){PanelRect r={x0,y0,x1,y1};return r;}\n#define MAKE_PANEL_RECT make_panel_rect\n\n'+code[end:]
        for symbol in ['g_gtmain_loc_string_block','g_gtmain_records_course_grid_state','g_gtos_frontend_scroll_state']:code=code.replace('extern char '+symbol+'[];','extern char *'+symbol+';')
        for old,new in records_map.items():code=re.sub(r'\b'+old+r'\b',new,code)
        write_changed(out/f'lic_records_{unit}.c',code)
    for unit in ['license_record','license_completion_masks']:
        prefix=''.join(f'#define {name} native_lic_record_{name}\n' for name in record_symbols)
        write_changed(out/f'lic_record_{unit}.c',prefix+(ROOT/f'src/GTMAIN/{unit}.c').read_text())
    license_units=['race_ctrl','race_ctrl_check','race_ctrl_finish','race_ctrl_abort','car_count_offtrack_wheels','car_corner_course_span','oval_track_distance']
    license_symbols=['race_ctrl_init','race_ctrl_check_car','race_ctrl_record_split_time','race_ctrl_record_lap_time','race_ctrl_record_target_time','race_ctrl_finish','race_ctrl_abort','car_count_offtrack_wheels','car_corner_course_span','oval_track_frame_set','oval_track_distance','course_distance','frame_rate_mode','g_gtmain_race_ctrl_state','g_gtmain_race_clock_ticks','g_gtmain_track_nodes_ptr','g_gtmain_oval_frame_origin','g_gtmain_oval_frame_axis_x','g_gtmain_oval_frame_axis_y']
    for unit in license_units:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        if unit=='race_ctrl_check':source=source[:source.index('void race_timing_reset(void)')]
        # Rename declarations in the shared header as well as definitions.
        prefix=''.join(f'#define {name} native_license_{name}\n' for name in license_symbols)
        source=source.replace(' << 4',' * 16')
        write_changed(out/f'license_{unit}.c',prefix+source)
    pit=(ROOT/'src/GTMAIN/tune_pit_menu.c').read_text()
    pit=pit[pit.index('int tune_pit_input(void)'):pit.index('int tune_pit_draw(int ot')]
    pit=pit.replace('g_gtmain_pit_scroll_menu','(&native_pit_scroll)')
    pit_map={'tune_pit_input':'native_pit_input','g_gtmain_menu_runner_ptr':'native_pit_input_ptr','g_gtmain_tune_submenu_state':'native_pit_submenu',
        'g_gtmain_pit_menu_status':'native_pit_status','g_gtmain_pit_choice_transmission':'native_pit_transmission','g_gtmain_pit_choice_start_confirm':'native_pit_start',
        'g_gtmain_pit_choice_exit_confirm':'native_pit_exit','g_gtmain_menu_exit_screen_desc':'native_pit_exit_screen','g_gtmain_tune_file_screen_desc':'native_pit_setup_screen',
        'g_gtmain_entry_grid_screen_desc':'native_pit_grid_screen'}
    pit_functions=['menu_bgm_poll','menu_set_fade_speed','menu_play_sfx_gtmain','apply_player_transmission','menu_stack_push','choice_input','choice_open_first','choice_open_second','scroll_menu_input','menu_step_cursor','play_sfx_pan_west']
    pit_map.update({name:'native_pit_'+name for name in pit_functions})
    for old,new in pit_map.items():pit=re.sub(r'\b'+old+r'\b',new,pit)
    pit_header='''#include "menu_scroll.h"
#include "choice.h"
extern char *native_pit_input_ptr;
extern struct ScrollMenu native_pit_scroll;
extern int native_pit_submenu,native_pit_status;
extern Choice native_pit_transmission,native_pit_start,native_pit_exit;
extern char native_pit_exit_screen[28],native_pit_setup_screen[28],native_pit_grid_screen[28];
void native_pit_menu_bgm_poll(void),native_pit_menu_set_fade_speed(int),native_pit_menu_play_sfx_gtmain(int),native_pit_apply_player_transmission(int);
int native_pit_menu_stack_push(int),native_pit_choice_input(Choice*,unsigned short*),native_pit_scroll_menu_input(struct ScrollMenu*,unsigned short*);
void native_pit_choice_open_first(Choice*),native_pit_choice_open_second(Choice*);
'''
    write_changed(out/'pit_input.c',pit_header+pit)
    for unit in ['choice_input','choice_open_first','choice_open_second','scroll_menu_input','menu_step_cursor']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        code=re.sub(r'__asm__\("\$\d+"\)','',code)
        code=re.sub(r'__asm__\s*\(""[^;]*\);','',code)
        code=re.sub(r'asm\(.*?\);','',code,flags=re.S)
        for name in pit_functions:code=re.sub(r'\b'+name+r'\b','native_pit_'+name,code)
        write_changed(out/f'pit_{unit}.c',code)
    for unit,old,new in [('spin_object_init','pad_info_act_gtos_alias','native_champion_init'),('spin_object_update','spin_object_update','native_champion_update')]:
        write_changed(out/f'champion_{unit}.c',(ROOT/f'src/GTMAIN/{unit}.c').read_text().replace(old,new))
    # Keep the original RNG body for reference tests; omit its linker-only alias.
    write_changed(out/'prize_random_reference.c',(ROOT/'src/GTMAIN/random.c').read_text().split('#if',1)[0])
    # Original event storage interleaves each event's trailing next-course pointer.
    # Convert that layout into typed native records rather than depending on link order.
    championship=(ROOT/'src/GTMAIN/race_credits_award.c').read_text()
    # Isolate the original executable reward routine for reference tests; its
    # PS1 linker-layout tables are supplied explicitly by the test fixture.
    credit_function=championship.split('void award_race_credits(int is_final)',1)[1].split('\nasm(',1)[0].strip()
    assert credit_function.startswith('{') and credit_function.endswith('}')
    credit_declarations='''typedef struct {int *purse;int event_tables[5];} ChampEventPurseEntry;
extern ChampEventPurseEntry g_gtmain_champ_event_purses[22];
extern char g_gtmain_player_finish_rank;
extern int g_gtmain_player_credits,g_gtmain_active_series_or_license_class;
void prize_result_menu(int,int,int,int,int);
void award_race_credits(int is_final)
'''
    write_changed(out/'championship_credit_reference.c',credit_declarations+credit_function+'\n')
    times=championship[championship.index('#if defined(VERSION_US)'):championship.index('/* The purse view')]
    write_changed(out/'championship_targets.c',times)
    body=championship.split('g_gtmain_champ_event_purses[21] = {',1)[1].split('struct LastRaceEvent',1)[0]
    rows=re.findall(r'\{\s*(\(void \*\)&\w+),\s*\{(.*?)\},?\s*\}',body,re.S)
    assert len(rows)==21
    symbols={}
    def pointer(expression,kind):
        expression=expression.strip()
        if expression=='0':return 'nullptr'
        name=re.search(r'&(\w+)',expression)[1]
        symbols[name]=kind
        offset=re.search(r'\+\s*\((\d+)\)',expression)
        if offset:
            assert int(offset[1])%4==0
            return f'{name}+{int(offset[1])//4}'
        return name
    courses='g_gtmain_megaspeed_sunday_courses+4';symbols['g_gtmain_megaspeed_sunday_courses']='char*'
    records=[]
    for purse,fields in rows:
        target,opponents,prizes,laps,next_course=[f.strip() for f in fields.split(',') if f.strip()]
        records.append('{'+','.join([courses,pointer(purse,'int'),pointer(target,'int'),pointer(opponents,'char*'),pointer(prizes,'char*'),str(int(laps))])+'},')
        courses=pointer(next_course,'char*')
    records.append('{'+courses+',g_gtmain_ssr11_enduro_purses+9,g_gtmain_world_enduro_spot_times+8,g_gtmain_ssr11_enduro_cars+13,g_gtmain_champ_prize_car_table+45,30},')
    declarations='extern "C" {\n'+''.join(f'extern {kind} {name}[];\n' for name,kind in symbols.items())+'}\n'
    write_changed(out/'championship_tables.hpp',declarations+'const ChampionshipRaw championship_raw[]={\n'+'\n'.join(records)+'\n};\n')
    # Original US localized part labels and stage-name pointer tables.
    part_labels=[]
    bss=(ROOT/'src/GTMENU/gtmenu_bss_hi.c').read_text()
    # Simulation entry reads the US championship trophies from shared save state.
    begin=bss.index('g_gtmenu_gtos_player_state:')
    end=bss.index('g_gtmenu_us_cup_results:',begin)
    assert sum(int(value) for value in re.findall(r'\.space\\t(\d+)',bss[begin:end]))==16556
    bss=bss[bss.index('g_gtmenu_eu_loc_str_buf:'):]
    offset=0
    for line in bss.splitlines():
        if 'g_gtmenu_cursor_target_y:' in line:break
        for label in re.findall(r'(g_gtmenu_loc_(?:part_\w+|already_owned_label)):',line):
            part_labels.append(f'constexpr unsigned {label}={offset};')
        space=re.search(r'space\\t(\d+)',line)
        if space:offset+=int(space[1])
    tables=(ROOT/'src/GTMENU/prepare_shop_part_preview.c').read_text()
    for match in re.finditer(r'(k_gtmenu_part_\w+_names):',tables):
        body=tables[match.end():].split('globl',1)[0].split('text',1)[0]
        offsets=re.findall(r'g_gtmenu_us_loc_str_buf \+ (0x[0-9a-f]+)',body)
        if offsets:part_labels.append(f'constexpr unsigned {match[1]}[]={{'+','.join(offsets)+'};')
    write_changed(out/'simulation_part_labels.hpp','\n'.join(part_labels)+'\n')
    shop_pages=[]
    page_table=(ROOT/'src/GTMENU/page_table_lookup.c').read_text()
    for name,page_id,kind,maker in re.findall(r'\{ "([^"]+)", (\d+), (\d+), (\d+) \}',page_table):
        if 165<=int(page_id)<=654:
            shop_pages.append(f'{{"{name.lower()}",{kind},{maker}}},')
    selectors=[]
    for kind,part,stage in re.findall(r'case (0x[0-9a-f]+): part_type = (0x[0-9a-f]+);(?: stage = (\d+);)? break;',tables):
        selectors.append(f'{{{kind},{part},{stage or "0"}}},')
    assert len(shop_pages)==490 and len(selectors)==49
    write_changed(out/'simulation_shop_pages.hpp','constexpr ShopPageEntry shop_pages[]={\n'+'\n'.join(shop_pages)+'\n};\nconstexpr ShopSelector shop_selectors[]={\n'+'\n'.join(selectors)+'\n};\n')
    reference=tables[:tables.index('signed char g_gtmenu_part_already_owned')]
    reference+='\nextern void* car_db_get_table(int);\nvoid set_part_settings(char*,int,unsigned char*);\nint reference_shop_select(int item_id,short car_id,int* selected_type,const CarData* input,CarData* output){\nCarData empty={0},car_after=*input;CarData* cur_car=&empty;ShopPreview g_gtmenu_tune_part_preview={0};int stage,part_type,i,found,already_fitted=0,check_upgrade=0;PartTableHeader* table;char* entries;\n'
    reference+=tables[tables.index('    stage = 0;'):tables.index('    build_tuned_car_spec(&g_gtmenu_tune_spec_before')]
    reference+='\n*selected_type=part_type;if(found>=0)set_part_settings((char*)&car_after,part_type,(unsigned char*)g_gtmenu_tune_part_preview.entry);*output=car_after;return found+1;\n}\n'
    write_changed(out/'simulation_shop_reference.c',reference)
    settings=(ROOT/'src/GTMENU/part_settings_2.c').read_text().split('asm(')[0]
    write_changed(out/'simulation_part_settings_reference.c',settings)
    purchase=(ROOT/'src/GTMENU/buy_part.c').read_text()
    purchase=re.sub(r'__asm__\("" : "=r"\(money\) : "0"\(money\)\);','',purchase)
    write_changed(out/'simulation_buy_part_reference.c',purchase)
    free_run=(ROOT/'src/GTMAIN/free_run_record_store.c').read_text()
    free_run='extern unsigned char reference_free_run_records[];\n'+free_run
    free_run=free_run.replace('base = (struct RunPair *)(data - 4740);','base = (struct RunPair *)(reference_free_run_records + 1176);')
    write_changed(out/'free_run_record_reference.c',free_run)
    # Native FreeRunRecords uses the original transient name buffer location.
    bss=(ROOT/'src/GTMAIN/gtmain_bss_hi.c').read_text()
    begin=bss.index('g_gtmain_save_data_buf:')
    end=bss.index('g_gtmain_player_name_entry_buf:',begin)
    assert 64+sum(int(value,16) for value in re.findall(r'\.space\\t(0x[0-9a-f]+)',bss[begin:end]))==45960
    pause=(ROOT/'src/GTMAIN/pause_menu_update.c').read_text()
    pause=re.sub(r'\bg_gtmain_', 'native_pause_',pause)
    for old,new in [('update_pause_menu','native_update_pause_menu'),('play_race_sfx','native_pause_sfx'),('pause_check_pads_us','native_pause_check_pads'),('replay_mode','native_pause_replay_mode')]:
        pause=re.sub(r'\b'+old+r'\b',new,pause)
    write_changed(out/'gtmain_pause_menu_update.c',pause)
    for unit in ['ai_update_catchup','ai_catchup_boost','ai_catchup_slowdown','car_progress','battle_apply_catchup','catchup_boost_level','tire_temperature_level']:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        source=source.replace('extern int g_gtmain_ai_rubberband_mode;','extern unsigned char g_gtmain_boost_and_tire_tune_bytes[];')
        source=source.replace('&g_gtmain_ai_rubberband_mode','(g_gtmain_boost_and_tire_tune_bytes+2)')
        source=source.replace('g_gtmain_track_nodes_ptr','native_catchup_length_ptr')
        source=source.replace('extern TuneBytes g_gtmain_tire_temp_tune_bytes;', 'extern unsigned char g_gtmain_boost_and_tire_tune_bytes[];\n#define g_gtmain_tire_temp_tune_bytes (*(TuneBytes *)(g_gtmain_boost_and_tire_tune_bytes + 9))')
        if unit=='tire_temperature_level':
            tables=(ROOT/'src/GTMAIN/physics_tables.c').read_text()
            begin=tables.index('    if (g_gtmain_race_setup_block.tire_temperature.max_temperature')
            end=tables.index('    for (i = 0; i < 2; i++)',begin)
            body=tables[begin:end]
            fields=['max_temperature','hot_grip_loss','pit_grip_thresh','min_temperature','cold_grip_loss','warn_temperature','warn_grip_loss']
            for index,field in enumerate(fields):
                body=body.replace('g_gtmain_race_setup_block.tire_temperature.'+field,f'g_gtmain_boost_and_tire_tune_bytes[{9+index}]')
            # Preserve the PS1 32-bit cold-loss write without pointer aliasing.
            body=body.replace('*(int *)g_gtmain_tire_cold_grip_loss_q12 =', 'g_gtmain_tire_cold_grip_loss_q12[0] =')
            declarations='extern int g_gtmain_tire_temp_max,g_gtmain_tire_hot_grip_loss_q12,g_gtmain_tire_pit_grip_thresh_q12,g_gtmain_tire_temp_cold_min,g_gtmain_tire_temp_warn_thresh,g_gtmain_tire_warn_grip_loss_q12;\nextern unsigned short g_gtmain_tire_cold_grip_loss_q12[2];\n'
            source+='\n'+declarations+'void native_init_tire_temperature(void){\n'+body+'g_gtmain_tire_cold_grip_loss_q12[1]=0;\n}\n'
        write_changed(out/f'gtmain_{unit}.c',source)
    engine=(ROOT/'src/GTMAIN/engine_sound.c').read_text().split('struct EngineBankSample {')[0]
    engine=engine.replace('extern short gt_sin_tbl[];', 'extern const short native_gt_sin[];')
    engine=engine.replace('gt_sin_tbl[', 'native_gt_sin[')
    engine=re.sub(r'\bvoice_', 'native_engine_voice_', engine)
    engine=engine.replace('#include "sound_driver.h"', '#include "native_engine_driver.h"')
    # Negative crossfade values use multiplication rather than undefined signed shifts.
    engine=engine.replace(' << 14', ' * 16384').replace('ratio << 10', 'ratio * 1024')
    write_changed(out/'gtmain_engine_sound.c',engine)
    pan_source=(ROOT/'src/GTMAIN/gtmain_sound_rdata.s').read_text().split('voice_pan_table:')[1]
    pan_words=[int(x,16) for x in re.findall(r'\$([0-9a-fA-F]{8})',pan_source)]
    pan=[part for word in pan_words for part in (word&65535,word>>16)]
    if len(pan)!=128:raise ValueError('Unexpected original audio pan table')
    write_changed(out/'audio_pan.h','// Original GTMAIN voice_pan_table.\ninline constexpr unsigned short audio_pan[128]={'+','.join(map(str,pan))+'};\n')
    pitch_source=(ROOT/'src/GTMAIN/gtmain_sound_rdata.s').read_text().split('voice_pitch_table:')[1].split('k_gtmain_seq_velocity_vol_tbl:')[0]
    pitch_words=[int(x,16) for x in re.findall(r'\$([0-9a-fA-F]{8})',pitch_source)]
    pitch=[part for word in pitch_words for part in (word&65535,word>>16)]
    if len(pitch)!=384:raise ValueError('Unexpected original audio pitch table')
    menu_tables=(ROOT/'src/GTOS/gtos_sound_rdata.s').read_text()
    velocity_section=menu_tables.split('k_gtos_seq_velocity_vol_table:')[1].split('gtos_pan_table:')[0]
    velocity_words=[int(x,16) for x in re.findall(r'\$([0-9a-fA-F]{8})',velocity_section)]
    velocity=[part for word in velocity_words for part in (word&65535,word>>16)]
    if len(velocity)!=128:raise ValueError('Unexpected original sequence velocity table')
    simulation_tables=(ROOT/'src/GTMENU/gtmenu_sound_rdata.s').read_text()
    sfx_source=(ROOT/'src/GTMENU/menu_sfx.c').read_text()
    sfx_table=sfx_source.split('struct SeEntry g_gtmenu_sfx_entry_table[12] = {')[1].split('};')[0]
    sfx_entries=re.findall(r'\{\s*(\d+),\s*(-?\d+),\s*(\d+),\s*(\d+)\s*\}',sfx_table)
    if len(sfx_entries)!=12:raise ValueError('Unexpected US Simulation effect table')
    write_changed(out/'simulation_sfx.h','// Original US GTMENU menu_sfx.c.\nstruct SimulationSfxEntry {unsigned char sample; signed char note; unsigned char volume,pan;};\ninline constexpr SimulationSfxEntry simulation_sfx[12]={'+','.join('{'+','.join(entry)+'}' for entry in sfx_entries)+'};\n')
    for label,end,expected in [('spu_pitch_table:','k_gtmenu_spu_volume_table:',pitch),('k_gtmenu_spu_volume_table:','spu_pan_table:',velocity),('spu_pan_table:',None,pan)]:
        section=simulation_tables.split(label)[1]
        if end:section=section.split(end)[0]
        words=[int(x,16) for x in re.findall(r'\$([0-9a-fA-F]{8})',section)]
        actual=[part for word in words for part in (word&65535,word>>16)]
        if actual!=expected:raise ValueError('Simulation audio table differs: '+label)
    write_changed(out/'sequence_velocity.h','// Original GTOS sequence velocity table.\ninline constexpr unsigned short sequence_velocity[128]={'+','.join(map(str,velocity))+'};\n')
    reverb_source=(ROOT/'src/GTMENU/spu_set_reverb_preset.c').read_text()
    bases=[int(x,16) for x in re.findall(r'0x([0-9a-f]+)',reverb_source.split('k_gtmenu_spu_reverb_base_addrs[10] = {')[1].split('};')[0])]
    presets=[int(x,16) for x in re.findall(r'0x([0-9a-f]+)',reverb_source.split('g_gtmenu_spu_reverb_presets[10][32] = {')[1].split('};')[0])]
    original=(ROOT/'src/GTOS/gtos_sound_data.s').read_text()
    for label,end,expected in [('k_gtos_spu_reverb_work_base:','k_gtos_spu_reverb_presets:',bases),('k_gtos_spu_reverb_presets:',None,presets)]:
        section=original.split(label)[1]
        if end:section=section.split(end)[0]
        words=[int(x,16) for x in re.findall(r'\$([0-9a-fA-F]{8})',section)]
        actual=[part for word in words for part in (word&65535,word>>16)]
        # The GTOS data section has three trailing zero words after the presets.
        if end is None:
            if actual[320:]!=[0]*6:raise ValueError('Unexpected GTOS reverb padding')
            actual=actual[:320]
        if actual!=expected:raise ValueError('Original reverb tables differ: '+label)
    if len(bases)!=10 or len(presets)!=320:raise ValueError('Unexpected reverb preset count')
    write_changed(out/'audio_reverb.h','// Original GTOS/GTMENU reverb tables, verified identical.\ninline constexpr unsigned short audio_reverb_bases[10]={'+','.join(map(str,bases))+'};\ninline constexpr unsigned short audio_reverb_presets[10][32]={'+','.join('{'+','.join(map(str,presets[i:i+32]))+'}' for i in range(0,320,32))+'};\n')
    for label,end,expected in [('gtos_pitch_table:','k_gtos_seq_velocity_vol_table:',pitch),('gtos_pan_table:',None,pan)]:
        section=menu_tables.split(label)[1]
        if end:section=section.split(end)[0]
        words=[int(x,16) for x in re.findall(r'\$([0-9a-fA-F]{8})',section)]
        if [part for word in words for part in (word&65535,word>>16)]!=expected:
            raise ValueError('GTOS/GTMAIN sound lookup tables differ')
    write_changed(out/'audio_pitch.h','// Original GTMAIN voice_pitch_table.\ninline constexpr unsigned short audio_pitch[384]={'+','.join(map(str,pitch))+'};\n')
    picker = (ROOT / 'src/GTMAIN/opponent_car_pick.c').read_text()
    if picker.count('char used[count];') != 1:
        raise ValueError('Opponent picker scratch layout changed')
    write_changed(out/'gtmain_opponent_car_pick.c',picker.replace('char used[count];','char used[6];'))
    colors = (ROOT / 'src/GTMAIN/car_color_group.c').read_text()
    table = bytes(map(int,re.findall(r'\d+',colors.split('= {')[1].split('}')[0])))
    from prepare_assets import unpack_pslz
    main_image, _ = unpack_pslz((ROOT/'data/GTMAIN.EXE').read_bytes())
    # The PS1 routine reads three bytes before this table for '-'. Recover that
    # byte explicitly instead of retaining an out-of-bounds native array read.
    at = main_image.find(table)
    if main_image.count(table) != 1 or at < 3 or main_image[at-3] != 0:
        raise ValueError('Unexpected original dash color class')
    colors = colors.replace('extern signed char k_gtmain_car_code_char_classes[52];','static signed char k_gtmain_car_code_char_classes[52];')
    colors = colors.replace("v2 = k_gtmain_car_code_char_classes[v1 - '0'];","v2 = v1 == '-' ? 0 : k_gtmain_car_code_char_classes[v1 - '0'];")
    write_changed(out/'gtmain_car_color_group.c',colors)
    line_units = ['course_lines_init','course_line_follow','course_line_pick',
                  'course_line_toward_1','course_line_toward_2','course_line_rejoin',
                  'course_line_pit_in','course_line_pit_stop','course_line_pit_entry','car_set_line']
    for unit in line_units:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        source=source.replace('#include "course_line.h"','#include "native_course_line.h"')
        source=source.replace('g_gtmain_course_line_tbl_ptr','native_line_table')
        source=source.replace('g_gtmain_track_nodes_ptr','native_line_length_ptr')
        source=source.replace('extern short gt_sin_tbl[];','extern const short *gt_sin_tbl;').replace('extern short gt_cos_tbl[];','extern const short *gt_cos_tbl;')
        for call in ['update_course_sector','grid_course_sector','course_distance','query_course_surface','probe_course_surface']:
            source=source.replace(call+'(', 'native_line_'+call+'(')
        source=source.replace('extern int g_gtmain_ai_rubberband_mode;','extern unsigned char g_gtmain_boost_and_tire_tune_bytes[];')
        source=source.replace('&g_gtmain_ai_rubberband_mode','(g_gtmain_boost_and_tire_tune_bytes+2)')
        source=re.sub(r'__asm__\("\$\d+"\)','',source)
        source=source.replace('__asm__("" : "=r"(sub) : "0"(sub));','')
        source=re.sub(r'\(\{ long long _p = (.*?); if \(_p < 0\) _p \+= 4095; \(int\)\(_p >> 12\); \}\)',r'((int)((\1)/4096))',source)
        source=re.sub(r'\(\{ int _t = (.*?); if \(_t < 0\) _t \+= 4095; _t >> 12; \}\)',r'((\1)/4096)',source)
        source=source.replace(' << 4',' * 16').replace(' << 12',' * 4096')
        if unit=='course_line_pick':
            # The pit fallback row contains -1 sentinels. Do not index before
            # the native table when a course has no pit line.
            source=source.replace('if (native_line_table->lines[id] != 0)', 'if (id >= 0 && native_line_table->lines[id] != 0)')
        if '({' in source or '__asm__' in source:raise ValueError(f'Unported driving line source {unit}')
        write_changed(out/f'gtmain_{unit}.c',source)
    line_header=(ROOT/'src/GTMAIN/course_line.h').read_text().replace('g_gtmain_course_line_tbl_ptr','native_line_table')
    write_changed(out/'native_course_line.h',line_header)
    for unit in ['race_standings_sort','arcade_finish_west','time_attack_finish_west','arcade_finish_update','time_attack_finish_update','battle_finish_west','battle_finish_update','speed_test_goal_start','special_event_finish_update','max_speed_finish_start']:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        source=source.replace('extern char g_gtmain_car_slots[];','extern CarSlot *g_gtmain_car_slots;')
        for name in ['g_gtmain_car_slots','g_gtmain_race_order_list_head','g_gtmain_grid_order_map',
                     'g_gtmain_total_entrant_slots','replay_mode','g_gtmain_car0_finish_place',
                     'g_gtmain_mirror_render_enable','g_gtmain_session_exit_code']:
            source=source.replace(name,'native_finish_'+name)
        source=source.replace('g_gtmain_us_finish_phase_timer','native_finish_timer').replace('g_gtmain_finish_phase_timer','native_finish_timer')
        source=source.replace('g_gtmain_us_finish_phase','native_finish_phase').replace('g_gtmain_finish_phase','native_finish_phase')
        source=source.replace('extern int native_finish_phase;','extern short native_finish_phase;').replace('extern int native_finish_timer;','extern short native_finish_timer;')
        for name in ['play_xa_track','finish_input_recording','choice_box_update_input','record_player_positions']:
            source=source.replace(name,'native_finish_'+name)
        write_changed(out/f'gtmain_{unit}.c',source)
    for unit in ['car_collision_detect','car_collision_project_corners','car_collision_resolve','car_collision_separate']:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        source=source.replace('extern short gt_sin_tbl[];','extern const short *gt_sin_tbl;').replace('extern short gt_cos_tbl[];','extern const short *gt_cos_tbl;')
        if unit=='car_collision_detect':
            start=source.index('#define OUTCODE_61F1C')
            end=source.index('static int car_collision_sweep_pair',start)
            source=source[:start]+'''static int OUTCODE_61F1C(int x,int y,int ymax,int ymin,int xmin,int xmax){
    return (y>=ymax?8:0)|(y<=ymin?4:0)|(x<=xmin?2:0)|(x>=xmax?1:0);
}

'''+source[end:]
        source=re.sub(r'\(\{ long long (_[pt]) = (.*?); if \(\1 < 0\) \1 \+= 4095; \(int\)\(\1 >> 12\); \}\)',r'((int)((\2)/4096))',source)
        source=re.sub(r'\(\{ int _t = (.*?); if \(_t < 0\) _t \+= 4095; _t >> 12; \}\)',r'((\1)/4096)',source)
        source=source.replace('#define SPAD ((ScratchPad *)0x1f800000)', 'static ScratchPad native_collision_scratch;\n#define SPAD (&native_collision_scratch)')
        source=source.replace(' << 12',' * 4096')
        if '0x1f800' in source or '__asm__' in source or '({' in source:raise ValueError(f'Unported collision source {unit}')
        write_changed(out/f'gtmain_{unit}.c',source)
    for unit in ['ai_drive_race','ai_sample_lookahead','car_update_ai','car_start','car_set_drive_mode','car_update_pit_state']:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        source='#include "car_physics.h"\nextern PhysScratch native_drivetrain_scratch;\n'+source
        source=source.replace('#include "course_line.h"','#include "native_course_line.h"')
        source=source.replace('g_gtmain_pit_menu_stage_flag','native_pit_service_stage')
        source=source.replace('g_gtmain_course_line_tbl_ptr','native_line_table').replace('g_gtmain_track_nodes_ptr','native_line_length_ptr')
        for old,new in [('g_gtmain_race_clock_ticks','native_ai_clock_ticks'),('g_gtmain_race_lap_limit','native_ai_lap_limit'),('start_countdown_frames','native_ai_countdown_frames'),('g_gtmain_frame_rate_alias','frame_rate')]:
            source=source.replace(old,new)
        source=source.replace('extern short gt_sin_tbl[];','extern const short *gt_sin_tbl;').replace('extern short gt_cos_tbl[];','extern const short *gt_cos_tbl;')
        source=re.sub(r'__asm__\("\$\d+"\)','',source)
        source=source.replace('*(int *)0x1f800000','native_drivetrain_scratch.step_time')
        source=source.replace('*(unsigned char *)(0x1f8001fc + (car_idx << 2))','((unsigned char*)native_drivetrain_scratch.ctrl)[car_idx*4]')
        source=source.replace('((ScratchCarInput *)0x1f8001fc)','((ScratchCarInput *)native_drivetrain_scratch.ctrl)')
        source=source.replace('(unsigned char *)0x1f8001fd','((unsigned char*)native_drivetrain_scratch.ctrl)+1')
        source=source.replace(' << 13',' * 8192').replace(' << 12',' * 4096')
        source=source.replace('int ai_drive_race(Car *car, int car_idx)','void ai_drive_race(Car *car, int car_idx)')
        if '0x1f800' in source or '__asm__' in source or '({' in source:raise ValueError(f'Unported AI source {unit}')
        write_changed(out/f'gtmain_{unit}.c',source)
    manifest = []
    for unit in BOOT_UNITS:
        path = ROOT / f'src/BOOT/{unit}.c'
        source = path.read_text()
        def remove_storage(match):
            block = match.group()
            # Each selected block is exclusively a common-storage directive.
            # Refuse future changed sources containing real instructions.
            strings = re.findall(r'"([^"\n]*)"', block)
            if not strings or any(not re.fullmatch(r'\\t\.comm\\t[A-Za-z_0-9]+, [0-9]+\\n', s) for s in strings):
                raise ValueError(f'Unexpected executable assembly in {path}')
            return '/* Native storage is declared in pc/boot.cpp. */'
        source = re.sub(r'^asm\(.*?^\);', remove_storage, source, flags=re.M | re.S)
        if re.search(r'\b(?:asm|__asm__)\s*\(', source):
            raise ValueError(f'Unported assembly in {path}')
        if unit == 'main':
            source = source.replace('void main(void)', 'void native_boot_main(void)')
        write_changed(out / f'boot_{unit}.c', f'/* Generated from src/BOOT/{unit}.c; do not edit. */\n' + source)
        manifest.append({'source': str(path.relative_to(ROOT)), 'sha256': hashlib.sha256(path.read_bytes()).hexdigest()})
    blob_source = ['/* Authenticated assets extracted from the user-provided US boot executable. */']
    for symbol, filename in [('k_boot_splash_main_gtzip', 'boot_splash_main.bin'), ('k_boot_splash_sub_gtzip', 'boot_splash_sub_us.bin')]:
        blob = (ROOT / 'pc/generated/assets' / filename).read_bytes()
        blob += bytes((-len(blob)) % 4)
        words = struct.unpack('<' + 'I' * (len(blob)//4), blob)
        blob_source.append(f'unsigned int {symbol}[] = {{')
        for i in range(0, len(words), 8):
            blob_source.append(','.join(f'0x{x:08x}u' for x in words[i:i+8]) + ',')
        blob_source.append('};')
        blob_source.append(f'unsigned int {symbol}_size = {len(blob)}u;')
    write_changed(out / 'boot_assets.c', '\n'.join(blob_source) + '\n')
    write_changed(out / 'sources.json', json.dumps(manifest, indent=2) + '\n')
    # Test-only reference: keep the original VLC control flow and table access.
    # Replace register constraints/compiler barriers and the GTE leading-zero
    # primitive with a native scalar operation; do not strip arbitrary assembly.
    reference = (ROOT / 'src/GTOS/mdec_vlc_decode.c').read_text()
    reference = re.sub(r'__asm__\("\$\d+"\)', '', reference)
    reference = re.sub(r'__asm__\s*(?:volatile\s*)?\(\s*""[^;]*\);', '', reference)
    reference = reference.replace('__asm__ volatile ("mtc2 %0, $30" : : "r"(buf));', '/* native leading-zero operation at read below */')
    reference = reference.replace('__asm__ volatile ("mfc2 %0, $31" : "=r"(lz));', 'lz = native_vlc_clz(buf);')
    reference = reference.replace('__builtin_alloca', '_alloca')
    if '__asm__' in reference:
        raise ValueError('Unrecognized assembly in original VLC reference')
    # MSVC spells alloca _alloca (<malloc.h>); glibc has alloca (<alloca.h>).
    portable_alloca = '#ifdef _MSC_VER\n#include <malloc.h>\n#else\n#include <alloca.h>\n#define _alloca alloca\n#endif\n'
    write_changed(out / 'reference_vlc.c', portable_alloca + 'int native_vlc_clz(unsigned int);\n' + reference)
    title = (ROOT / 'src/GTOS/title_screen_update.c').read_text()
    marker = '\n#if defined(VERSION_US) || defined(VERSION_EU)\nasm('
    code, aliases = title.split(marker, 1)
    if not all(name in aliases for name in ['g_gtos_title_cursor_index_us', 'g_gtos_title_cursor_index_eu']):
        raise ValueError('Unexpected title cursor aliases')
    # Native title code references the canonical symbol; linker-only regional
    # aliases are unnecessary. No gameplay statements follow this alias block.
    if not aliases.rstrip().endswith(');\n#endif'):
        raise ValueError('Unexpected code after title cursor aliases')
    write_changed(out / 'gtos_title_screen_update.c', code + '\n')
    lookup = (ROOT / 'pc/generated/assets/gtos_mdec_vlc.bin').read_bytes()
    table_code = ['#include <stdint.h>', 'const uint8_t native_gt_vlc_table[3072] = {']
    for i in range(0,len(lookup),32):
        table_code.append(','.join(str(b) for b in lookup[i:i+32]) + ',')
    table_code.append('};')
    write_changed(out / 'gtos_codec_table.c', '\n'.join(table_code) + '\n')
    # Font metrics are data, not executable MIPS. Rebuild the assembler's
    # relocation table using native C pointers into the authenticated blobs.
    font_asm = (ROOT / 'src/GTOS/gtos_fonts_us.s').read_text()
    race_font_asm=(ROOT/'src/GTMAIN/gtmain_fonts.s').read_text().split('\telseif\tdef(VERSION_EU)')[1]
    # The first elseif belongs to exports; the next one ends the US data.
    race_font_asm=race_font_asm.split('\telseif\tdef(VERSION_EU)')[0]
    font_code = ['/* Original US font data, with native pointer relocations. */']
    for font in range(4):
        blob = (ROOT / f'pc/generated/assets/gtend_font{font}.bin').read_bytes()
        words = struct.unpack('<' + 'I' * (len(blob)//4), blob)
        offsets = [int(x, 16) for x in re.findall(rf'dw\s+font{font}_glyphs\+\$([0-9a-f]+)', font_asm)]
        race_offsets=[int(x,16) for x in re.findall(rf'dw\s+k_gtmain_font{font}_glyph_metrics\+\$([0-9a-f]+)',race_font_asm)]
        if race_offsets!=offsets:raise ValueError('GTMAIN and GTOS font kerning differ')
        if len(offsets) != 256 or any(x % 4 or x < 2048 or x + 128 > len(blob) for x in offsets):
            raise ValueError(f'Invalid font {font} kerning relocations')
        font_code.append(f'unsigned int font{font}_glyphs[] = {{')
        for i in range(0, len(words), 8):
            font_code.append(','.join(f'0x{x:08x}u' for x in words[i:i+8]) + ',')
        font_code.append('};')
        font_code.append(f'unsigned int *font{font}_kerns[256] = {{')
        for i in range(0, 256, 8):
            font_code.append(','.join(f'font{font}_glyphs+{x//4}' for x in offsets[i:i+8]) + ',')
        font_code.append('};')
    atlas = (ROOT / 'pc/generated/assets/gtend_credits_gfx.bin').read_bytes()
    font_code.append(f'const unsigned char native_font_atlas[{len(atlas)}] = {{')
    for i in range(0, len(atlas), 32):
        font_code.append(','.join(str(x) for x in atlas[i:i+32]) + ',')
    font_code.extend(['};', f'const unsigned int native_font_atlas_size = {len(atlas)};'])
    write_changed(out / 'gtos_font_data.c', '\n'.join(font_code) + '\n')
    menu_asm=(ROOT/'src/GTMENU/gtmenu_fonts.s').read_text()
    menu_code=['/* Authenticated US Simulation font data; host pointer relocations. */']
    for font,symbol in [(0,'k_gtmenu_font0_glyphs'),(1,'menuFont24Data')]:
        blob=(ROOT/f'pc/generated/assets/gtmenu_font{font}.bin').read_bytes()
        offsets=[int(x,16) for x in re.findall(rf'dw\s+{symbol}\+\$([0-9a-f]+)',menu_asm)][:256]
        if len(offsets)!=256 or any(x%4 or x<2048 or x+128>len(blob) for x in offsets):raise ValueError('Invalid Simulation kerning offsets')
        words=struct.unpack('<'+'I'*(len(blob)//4),blob)
        menu_code.append(f'unsigned int simulation_font{font}_glyphs[]={{'+','.join(str(x)+'u' for x in words)+'};')
        menu_code.append(f'unsigned int *simulation_font{font}_kerns[256]={{'+','.join(f'simulation_font{font}_glyphs+{x//4}' for x in offsets)+'};')
    blob=(ROOT/'pc/generated/assets/gtmenu_atlas01.bin').read_bytes()
    menu_code.append('const unsigned char simulation_font_atlas[]={'+','.join(map(str,blob))+'};')
    menu_code.append(f'const unsigned int simulation_font_atlas_size={len(blob)};')
    write_changed(out/'simulation_font_data.c','\n'.join(menu_code)+'\n')
    for unit in ['scroll_menu_poll', 'scroll_menu_draw', 'choice_draw']:
        source = (ROOT / f'src/GTOS/{unit}.c').read_text()
        source = re.sub(r'__asm__\("\$\d+"\)', '', source)
        source = re.sub(r'__asm__\s*(?:volatile\s*)?\(\s*""[^;]*\);', '', source)
        source = source.replace('__attribute__((aligned(4)))', '').replace('__inline__', '__inline')
        if re.search(r'\b(?:asm|__asm__)\s*\(', source):
            raise ValueError(f'Unported assembly in {unit}')
        write_changed(out / f'gtos_{unit}.c', source)
    badge=(ROOT / 'src/GTOS/draw_car_badge.c').read_text()
    logos=re.search(r'TextureSprite g_gtos_arcade_maker_logo_sprites\[21\] = \{.*?\n\};',badge,re.S).group()
    counts=re.search(r'unsigned char k_gtos_arcade_maker_car_counts\[12\] = \{[^;]+;',badge).group()
    write_changed(out / 'gtos_maker_data.c','#include "texture_sprite.h"\n'+logos.replace('TextureSprite g_gtos_arcade_maker_logo_sprites','const TextureSprite native_arcade_logo_defaults')+'\n'+counts+'\n')
    spec_body=re.search(r'char g_gtos_arcade_car_spec_table\[400\] = \{(.*?)\};',badge,re.S).group(1)
    spec_values=[int(x)&255 for x in re.findall(r'-?\d+',spec_body)]
    if len(spec_values)!=400:raise ValueError('Unexpected arcade car specification table')
    write_changed(out/'gtos_car_specs.c','const unsigned char native_car_specs[400] = {'+','.join(map(str,spec_values))+'};\n')
    arcade_tables=(ROOT/'src/GTOS/arcade_set_screen_colors.c').read_text()
    generated_tables=[]
    for name,native_name in [('k_gtos_arcade_car_slot_map','native_car_slots'),('k_gtos_carcade_maker_base_entries','native_car_first_entries')]:
        match=re.search(r'unsigned char '+name+r'\[\d+\] = \{.*?\};',arcade_tables,re.S)
        if not match:raise ValueError('Missing original car map '+name)
        generated_tables.append(match.group().replace('unsigned char '+name,'const unsigned char '+native_name))
    generated_tables.append(counts.replace('unsigned char k_gtos_arcade_maker_car_counts','const unsigned char native_car_counts'))
    write_changed(out/'gtos_car_maps.c','\n'.join(generated_tables)+'\n')
    for unit in ['maker_select','maker_select_enter_west','maker_select_draw_us']:
        source=(ROOT / f'src/GTOS/{unit}.c').read_text()
        source=source.replace('g_gtos_maker_scroll_menu_jp','g_gtos_maker_scroll_menu_us')
        source=source.replace('extern struct ScrollMenuItem g_gtos_maker_menu_item_01_us;', '')
        source=source.replace('g_gtos_maker_menu_item_01_us.flags','g_gtos_maker_scroll_menu_us.items[1].flags')
        source=source.replace('extern TextureSprite g_gtos_arcade_maker_sprites_us[12];',
            'extern TextureSprite g_gtos_arcade_maker_logo_sprites[21];\n#define g_gtos_arcade_maker_sprites_us (g_gtos_arcade_maker_logo_sprites + 1)')
        write_changed(out / f'gtos_{unit}.c',source)
    # Keep the original menu stack, slide and frame dispatch functions. The
    # later kanji-cache upload code belongs to a separate native text backend.
    menu_loop = (ROOT / 'src/GTOS/menu_loop.c').read_text()
    menu_loop = menu_loop[menu_loop.index('void menu_draw_frame(void)'):menu_loop.index('int menu_screen_noop(void)')]
    menu_loop = menu_loop.replace('printf((int)"menu escape com.\\n");', '/* Native caller observes exiting. */')
    # MIPS variable shifts mask their count; C shifting by 32 is undefined.
    menu_loop = menu_loop.replace('k_gtos_ui_blink_pattern_mask >> v4', 'k_gtos_ui_blink_pattern_mask >> (v4 & 31)')
    prefix = '''#include "menu_context.h"
extern struct MenuContext *g_gtos_active_menu_ctx;
extern signed char g_gtos_ui_pulse_frame, blink_on;
extern char g_gtos_ui_blink_phase[4], g_gtos_menu_overlay_active;
static unsigned int k_gtos_ui_blink_pattern_mask = 0x00ffffff;
int invoke_callback(int);
int menu_pop_screen(void);
void menu_set_footer_mode(int);
int menu_poll_pads(void);
void kanji_cache_disable(void);
void kanji_cache_init(void);
void menu_draw_screen(int,int,int,int);
'''
    write_changed(out / 'gtos_menu_loop.c', prefix + menu_loop)
    def option_symbols(code):
        code=re.sub(r'\bg_gtos_\w+\b',lambda m:'native_options_'+m.group(),code)
        for name in ['option_edit_general','option_edit_view_status','option_clamp_value','option_view_volume_index','menu_play_sfx','apply_volume']:
            code=re.sub(r'\b'+name+r'\b','native_options_'+name,code)
        return code
    for unit in ['option_edit_general','option_clamp_value','option_view_volume_index']:
        code=(ROOT/f'src/GTOS/{unit}.c').read_text()
        code=code.replace('extern char g_gtos_options_ptr[];','extern struct Options* native_option_storage;\n#define g_gtos_options_ptr ((char*)&native_option_storage)')
        write_changed(out/f'gtos_native_{unit}.c',option_symbols(code))
    code=(ROOT/'src/GTOS/option_screen_update.c').read_text()
    code=code[code.index('static void option_edit_view_status'):code.index('int option_screen_update(void)\n{')].replace('static void','void',1)
    declarations='''#include "options.h"
extern struct Options* native_option_storage;
#define g_gtos_options_ptr ((char*)&native_option_storage)
extern int g_gtos_opt_view_status_cursor;
extern unsigned short g_gtos_opt_view_status_limits[4],g_gtos_opt_view_vol_fov_values[4];
void menu_play_sfx(int);
int option_clamp_value(int,int,int),option_view_volume_index(int);
'''
    code=code.replace('((unsigned short *)&g_gtos_opt_view_status_limits)','g_gtos_opt_view_status_limits')
    code=code.replace('((short *)&g_gtos_opt_view_vol_fov_values)','g_gtos_opt_view_vol_fov_values')
    code=code.replace('(int)(char *)&g_gtos_options_ptr','(int)&native_option_storage')
    write_changed(out/'gtos_native_option_edit_view_status.c',option_symbols(declarations+code))
    for unit in ['option_draw_general_page','view_status','options_meter_bar_draw','option_draw_choice_row']:
        if unit=='option_draw_choice_row':
            code=(ROOT/'src/GTOS/option_screen_update.c').read_text()
            code=code[code.index('int option_draw_choice_row('):code.index('\n#if defined(VERSION_US) || defined(VERSION_EU)\nasm(')]
            code='void bmp_font_select(int);void bmp_font_set_color(unsigned);int pack_gray_rgb(int);int draw_text_kerned(int,int,int,int,int);\n'+code
        else:code=(ROOT/f'src/GTOS/{unit}.c').read_text()
        for pointer in ['g_gtos_options_ptr','g_gtos_active_options_ptr']:
            code=code.replace('extern char '+pointer+'[];','extern struct Options* native_option_storage;\n#define '+pointer+' ((char*)&native_option_storage)')
        for label in ['k_gtos_str_2p_battle_jp','k_gtos_jp_opt_sound_label','k_gtos_jp_opt_analog_ctrl_label','g_gtos_view_status_heading_str']:
            code=code.replace('char '+label+'[]','char *'+label)
        for label in ['g_gtos_opt_on_off_labels_west','g_gtos_opt_view_pos_labels_west','g_gtos_opt_chase_view_labels_west']:
            code=code.replace('char '+label+'[]','char *'+label+'[]')
        code=code.replace('char g_gtos_opt_view_vol_cfg_west[28]','char *g_gtos_opt_view_vol_cfg_west[3]')
        for name in ['option_draw_general_page','option_draw_view_page_west','options_meter_bar_draw','option_draw_choice_row',
                     'k_gtos_str_2p_battle_jp','k_gtos_jp_opt_sound_label','k_gtos_jp_opt_analog_ctrl_label']:
            code=re.sub(r'\b'+name+r'\b','native_options_'+name,code)
        write_changed(out/f'gtos_native_{unit}.c',option_symbols(code))

    for unit in ['arcade_top_update','arcade_top_draw','arcade_top_enter','arcade_top_return',
                 'arcade_level_update','arcade_level_draw','arcade_level_enter','draw_color_swatch']:
        source=(ROOT / f'src/GTOS/{unit}.c').read_text()
        source=re.sub(r'__asm__\("\$\d+"\)', '', source)
        source=re.sub(r'__asm__\s*(?:volatile\s*)?\(\s*""[^;]*\);', '', source)
        # These are assembler comments used only for matching code layout.
        source=re.sub(r'__asm__\s+volatile\s*\("#(?:m2|c0|c1|c2)"\);', '', source)
        source=source.replace('__inline__','__inline')
        source=source.replace('g_gtos_quick_arcade_menu_draw','g_gtos_quick_arcade_menu')
        if re.search(r'\b(?:asm|__asm__)\s*\(',source):
            raise ValueError(f'Unported assembly in {unit}')
        write_changed(out / f'gtos_{unit}.c', source)

    source=(ROOT/'src/GTOS/clear_info_course_card.c').read_text()
    quick_names=['quick_menu_update','spin_quick_menu_car','quick_menu_car_preview_us','quick_menu_car_preview',
        'quick_menu_car_preview_eu','menu_stack_push','menu_play_sfx_gtmain','menu_bgm_poll','draw_car_preview',
        'mc_prepare_ghost_load','mc_prepare_current_replay_save','current_course','scroll_menu_input','menu_step_cursor']
    def quick_symbols(code):
        code=re.sub(r'\bg_gtmain_\w+\b',lambda m:'native_quick_'+m.group(),code)
        code=code.replace('g_gtos_memcard_screen_desc','native_quick_memcard_screen_desc')
        for name in quick_names:code=re.sub(r'\b'+name+r'\b','native_quick_'+name,code)
        return code
    write_changed(out/'quick_menu_native.h',quick_symbols((ROOT/'src/GTMAIN/quick_menu.h').read_text()))
    for unit in ['quick_menu_update','spin_quick_menu_car','scroll_menu_input','menu_step_cursor']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        if unit=='spin_quick_menu_car':
            code=code.replace('extern short g_gtmain_quick_menu_car_yaw;', '#include "quick_menu_native.h"\n#define g_gtmain_quick_menu_car_yaw (g_gtmain_quick_menu_state.car_yaw)')
        code=code.replace('#include "quick_menu.h"','#include "quick_menu_native.h"')
        code=re.sub(r'__asm__\("\$\d+"\)','',code)
        code=re.sub(r'__asm__\s*\(""[^;]*\);','',code)
        code=re.sub(r'asm\(.*?\);','',code,flags=re.S)
        write_changed(out/f'gtmain_quick_{unit}.c',quick_symbols(code))
    tables=(ROOT/'src/GTMAIN/gtmain_race_menu_data_west.inc').read_text()
    import ast
    bss=(ROOT/'src/GTMAIN/gtmain_bss_hi.c').read_text().split('#elif')[0]
    cursor=0;message_labels={}
    for quoted in re.findall(r'"(?:[^"\\]|\\.)*"',bss):
        line=ast.literal_eval(quoted)
        for label in re.findall(r'\b([A-Za-z_]\w*):',line):message_labels[label]=cursor
        size=re.search(r'\.space\s+(0x[0-9a-fA-F]+|\d+)',line)
        if size:cursor+=int(size.group(1),0)
    label_base=message_labels['g_gtmain_loc_string_block']
    label_values={name:value-label_base for name,value in message_labels.items()}
    chart_labels=['g_gtmain_unit_power_ps','g_gtmain_unit_rpm_upper','g_gtmain_us_str_rpm_label','g_gear_label_1','g_gear_label_2','g_gear_label_3','g_gear_label_4','g_gear_label_5','g_gear_label_6']
    write_changed(out/'chart_labels.hpp','\n'.join(f'constexpr unsigned chart_offset_{name}={label_values[name]};' for name in chart_labels)+'\n')
    chart_map={'font_set_face':'bmp_font_select','font_set_tint':'bmp_font_set_color','menu_gray_color':'pack_gray_rgb','menu_palette_color_gtmain':'native_results_menu_palette_color_gtmain','draw_rect_poly':'add_rect_f4','draw_spaced_text':'draw_text_kerned','crt_sprintf_gtos_alias':'sprintf','crt_strlen':'strlen'}
    for unit in ['dyno_chart_draw','dyno_peak_draw_us','gear_chart_draw','chart_line_draw','chart_curve_draw']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        if unit=='gear_chart_draw':code=code[:code.rindex('\n#if defined(VERSION_US)')]
        if unit=='dyno_chart_draw':
            # The recovered tick spacing is in tenths of kg-m; US curves are
            # tenths of lb-ft. Keep the curve and units, but prevent tick text
            # from overlapping at the original 80-pixel axis height.
            code=code.replace('for (i = step; i < max_torque + step; i += step)', 'while ((step * 80) / max_torque < 9) step += 100;\n        for (i = step; i < max_torque + step; i += step)')
        code=re.sub(r'^(?:void|int) crt_(?:sprintf_gtos_alias|strlen)\([^\n]*;\n','',code,flags=re.M)
        code=code.replace('__attribute__((aligned(4)))','').replace('static inline','static __inline')
        for name in ['g_gtmain_unit_power_ps','g_gtmain_unit_rpm_upper','g_gtmain_us_str_rpm_label']:
            code=code.replace('char '+name+'[]','char *'+name)
        for old,new in chart_map.items():code=re.sub(r'\b'+old+r'\b',new,code)
        names=['dyno_chart_draw','dyno_peak_draw_us','gear_chart_draw','chart_line_draw','chart_curve_draw','draw_line_f2','draw_text_fixed_pitch','car_calc_gear_chart','g_gtmain_car_specs','g_gtmain_unit_power_ps','g_gtmain_unit_rpm_upper','g_gtmain_us_str_rpm_label','k_gtmain_gear_graph_gear_labels','dyno_decimal_format']
        for name in names:code=re.sub(r'\b'+name+r'\b','native_chart_'+name,code)
        write_changed(out/f'chart_draw_{unit}.c','#include <stdio.h>\n#include <string.h>\nextern const char native_chart_dyno_decimal_format[4];\n'+code)
    write_changed(out/'license_menu_labels.hpp','\n'.join(f'constexpr unsigned license_menu_offset_{name}={label_values[name]};' for name in ['g_gtmain_str_menu_start','g_gtmain_str_menu_records','g_rpl_lbl_4','g_gtmain_str_results_title'])+'\n')
    write_changed(out/'pit_labels.hpp','\n'.join(f'constexpr unsigned pit_offset_{name}={label_values[name]};' for name in ['g_gtmain_str_start_qualify_prompt','k_gtmain_mc_files_free_fmt','g_rpl_lbl_4'])+'\n'+f'constexpr unsigned pit_help_base={message_labels["g_tune_txt_800765B4"]-message_labels["g_gtmain_pitmenu_locale_text_bank"]};\n')
    label_values.update({'MENU_LABEL_14':label_values['g_gtmain_str_menu_records']+0x14,
        'MENU_LABEL_SAVE':label_values['g_gtmain_str_menu_start']+9,
        'MENU_LABEL_08':label_values['g_gtmain_str_menu_records']+8,
        'MENU_LABEL_22':label_values['g_gtmain_str_menu_records']+0x22,
        'MENU_LABEL_3C':label_values['g_gtmain_str_menu_records']+0x3c,
        'MENU_LABEL_60':label_values['g_gtmain_str_menu_records']+0x60})
    label_values['CHAMPIONSHIP_TITLE']=label_values['g_gtmain_us_str_challenge_400m']
    table_code=[]
    for kind in ['single_race','time_attack','hifi','start','2p_vs','championship_next','championship_end','challenge']:
        rows=re.search(r'g_gtmain_qm_'+kind+r'_items\[\d+\] = \{(.*?)\n\};',tables,re.S).group(1)
        pairs=re.findall(r'\{\s*(\d+),\s*(\d+),',rows)
        labels=[]
        for expression in re.findall(r'\{\s*\d+,\s*\d+,\s*([^}]+)\}',rows):
            parts=expression.strip().split('+');labels.append(label_values[parts[0].strip()]+sum(int(p.strip(),0) for p in parts[1:]))
        table_code.append('inline constexpr unsigned quick_'+kind+'_labels[] = {'+','.join(map(str,labels))+'};')
        action_kind='2p_battle' if kind=='2p_vs' else kind
        actions=re.search(r'k_gtmain_qm_'+action_kind+r'_actions\[\d+\] = \{([^}]+)\}',tables).group(1)
        table_code.append('inline constexpr unsigned char quick_'+kind+'_items[][2] = {'+','.join('{'+a+','+b+'}' for a,b in pairs)+'};')
        table_code.append('inline constexpr char quick_'+kind+'_actions[] = {'+actions+'};')
    write_changed(out/'quick_tables.hpp','\n'.join(table_code)+'\n')
    for unit in ['quick_menu_draw','race_menu_names','scroll_menu_height']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        code=re.sub(r'asm\(.*?\);','',code,flags=re.S)
        code=code.replace('#include "quick_menu.h"','#include "quick_menu_native.h"')
        for name in ['g_gtmain_locale_text_bank_off_on','g_gtmain_str_menu_ghost']:
            code=code.replace('char '+name+'[]','char *'+name)
        code=code.replace('extern short g_gtmain_us_session_options_block;','extern unsigned char g_gtmain_us_session_options_block[16];')
        mappings={'font_set_face':'bmp_font_select','font_set_mode':'font_set_code','font_set_tint':'bmp_font_set_color',
            'font_text_width_spaced_gtos_us':'font_text_width_spaced','draw_spaced_text':'draw_text_kerned',
            'menu_palette_color_gtmain':'native_results_menu_palette_color_gtmain'}
        for old,new in mappings.items():code=re.sub(r'\b'+old+r'\b',new,code)
        for name in ['quick_menu_draw','draw_race_menu_names','car_name_by_index','course_name_by_index','strip_arcade_course_prefix']:
            code=re.sub(r'\b'+name+r'\b','native_quick_'+name,code)
        write_changed(out/f'gtmain_quick_draw_{unit}.c',quick_symbols(code))
    write_changed(out/'quick_labels.hpp','\n'.join(f'inline constexpr unsigned quick_offset_{name}={label_values[name]};' for name in ['g_gtmain_str_menu_ghost','g_gtmain_us_str_end_menu_base','CHAMPIONSHIP_TITLE','g_gtmain_us_str_challenge_400m','g_gtmain_us_str_challenge_1000m','g_gtmain_str_challenge_max_speed_or_eu_rpm'])+'\n')
    setup_kinds=['spring_rate','ride_height','damper','camber','stabilizer','brake_balance','turbo_boost','gear_ratios','downforce']
    setup_header=['#pragma once','typedef struct { char *label; short min,max,value,flags,offset,pad; } NativeSetupSlider;']
    for kind in setup_kinds:
        count=8 if kind=='gear_ratios' else 1 if kind=='turbo_boost' else 2
        name='native_setup_data_g_gtmain_slider_'+kind
        setup_header.append(f'extern NativeSetupSlider {name}'+(';' if count==1 else f'[{count}];'))
        for side,index in [('front',0),('rear',1)] if count==2 else [('',0)]:
            for field,member in [('val','value'),('min','min'),('max','max')]:
                alias=name+('_'+side if side else '')+'_'+field
                setup_header.append(f'#define {alias} ({name}'+('' if count==1 else f'[{index}]')+f'.{member})')
    write_changed(out/'setup_data_native.h','\n'.join(setup_header)+'\n')
    setup_car=(ROOT/'src/GTMAIN/car_setup.h').read_text().replace('#include <sys/types.h>','typedef unsigned char u_char; typedef unsigned short u_short;')
    write_changed(out/'setup_car_native.h',setup_car)
    setup_units=['setting_load_'+kind for kind in setup_kinds]+['setting_save_'+kind for kind in setup_kinds if kind!='downforce']+['tune_write_downforce','setup_level_to_value']
    for unit in setup_units:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        if unit=='tune_write_downforce':code=code[:code.index('#if')].replace('static void','void')
        code=re.sub(r'asm\(.*?\);','',code,flags=re.S)
        code=re.sub(r'typedef struct\s*\{[^}]*\}\s*SettingItem;','',code)
        code=re.sub(r'struct DamperAdjustment\s*\{[^}]*\};','',code)
        code=code.replace('struct DamperAdjustment','NativeSetupSlider')
        code=re.sub(r'\bSettingItem\b','NativeSetupSlider',code)
        code=re.sub(r'extern (?:int|short) g_gtmain_slider_\w+;','',code)
        code=code.replace('"car_setup.h"','"setup_car_native.h"')
        code=re.sub(r'\b(g_gtmain_\w+|k_gtmain_car_part_slot_offsets|car_db_section_ptr|setup_level_to_value|rebuild_player_car_spec|setting_(?:load|save)_\w+|tune_write_downforce)\b',lambda m:'native_setup_data_'+m[0],code)
        if unit=='setup_level_to_value':code=code.replace('int v = a0 +','if (a3 <= 1) return a0;\n    int v = a0 +')
        write_changed(out/f'setup_data_{unit}.c','#include "setup_data_native.h"\n'+code)
    slider_names=['tune_setting_input','setting_slider_input','menu_step_cursor','menu_set_fade_speed','menu_play_sfx_gtmain',
        'menu_bgm_poll','tune_setting_write','g_gtmain_setup_selected_category','g_gtmain_active_slider_menu',
        'g_gtmain_tune_setup_tab_index','g_gtmain_menu_runner_ptr']
    for unit in ['tune_setting_input','setting_slider_input','menu_step_cursor']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        code=re.sub(r'__asm__\s*\(""[^;]*\);','',code)
        code='\n'.join('#define '+name+' native_setup_'+name for name in slider_names)+'\n'+code
        write_changed(out/f'setup_{unit}.c',code)
    setup_draw_map={'setting_slider_list_draw':'native_setup_draw_list','setting_slider_row_draw':'native_setup_draw_row',
        'tune_value_sprites_draw':'native_setup_draw_value','tune_number_sprite_draw':'native_setup_draw_number',
        'g_gtmain_frontend_icon_sprites':'native_setup_draw_icons','g_gtmain_tuning_digit_and_cursor_sprites':'native_setup_draw_digits',
        'k_gtos_front_icon7_tpage':'native_setup_draw_icon7_page','k_gtos_front_icon7_wh':'native_setup_draw_icon7_wh','k_gtos_front_icon7_uv':'native_setup_draw_icon7_uv',
        'font_set_face':'bmp_font_select','font_set_mode':'font_set_code','font_set_tint':'bmp_font_set_color',
        'draw_rect_poly':'add_rect_f4','draw_rect_outline':'add_rect_outline','add_sprite_prim':'add_sprt','add_tpage_prim':'add_draw_mode',
        'draw_flat_triangle':'add_poly_f3','draw_arrow_up_gtmain':'native_setup_draw_arrow_up','draw_arrow_down_gtmain':'native_setup_draw_arrow_down',
        'menu_palette_color_gtmain':'native_results_menu_palette_color_gtmain','menu_gray_color':'pack_gray_rgb','menu_pulse_channel_gtmain':'menu_pulse_channel',
        'font_text_width_spaced_gtos_us':'font_text_width_spaced','draw_spaced_text':'draw_text_kerned'}
    for unit in ['tune_populate_part_slots','part_get_type','part_fits_car']:
        code=(ROOT/f'src/GTOS/{unit}.c').read_text().replace('#include <sys/types.h>','')
        code=code.replace('#include "part_table.h"','struct DbHdr;\nchar *table_row(int,int,struct DbHdr*);')
        code=code.replace('extern unsigned char part_car_offset[24];','static unsigned char part_car_offset[24];')
        names=['tune_populate_part_slots','part_get_type','part_fits_car','table_row','g_gtmain_us_current_car_ptr','g_gtmain_us_owned_parts_ptr','g_gtos_us_shared_scratch_buf','part_count_stub_us','part_owned_bitmap','k_gtmain_empty_text_label','k_gtmain_tire_compound_slot_order']
        for name in names:code=re.sub(r'\b'+name+r'\b','native_owned_'+name,code)
        code=re.sub(r'printf\([^;]*\);','(void)0;',code)
        write_changed(out/f'owned_{unit}.c',code)
    setup_draw_map.update({name:'native_setup_draw_'+name for name in ['setup_page_draw','setup_row_pair_draw','setup_row_single_draw','setup_row_gears_draw','setup_row_set_color','tune_value_text_draw','fixed_number_text_width','draw_fixed_number_text']})
    setup_draw_map.update({'font_string_width':'font_string_width_gtos','font_print_string':'bmp_font_draw_string','font_draw_mono_string':'menu_font_draw_mono_string'})
    setup_draw_map['tune_icon_menu_draw']='native_setup_draw_category_icons'
    part_data=(ROOT/'src/GTMAIN/gtmain_tune_data.c').read_text()
    part_defs=[]
    types=[34,16,17,33,31,32,20,35,27,23,22,18,29,26,24]
    title_names=[];preview_ids=[]
    for group in ['suspension','engine','drivetrain','aspiration']:
        title_block=re.search(r'char \*k_gtmain_tune_'+group+r'_part_titles\[\d+\] = \{(.*?)\};',part_data,re.S).group(1)
        title_names+=re.findall(r'\(char \*\)(\w+)',title_block)
        icon_block=re.search(r'unsigned char k_gtmain_tune_'+group+r'_icon_ids\[\d+\] = \{(.*?)\};',part_data,re.S).group(1)
        preview_ids += [int(v,0) for v in re.findall(r'0x[0-9a-f]+',icon_block)][:len(re.findall(r'\(char \*\)(\w+)',title_block))]
    for index,category in enumerate(types):
        name='g_gtmain_tune_tire_options' if index==0 else f'g_tune_opts_{index}'
        block=re.search(r'struct PartLabel '+name+r'\[\d+\] = \{(.*?)\};',part_data,re.S).group(1)
        labels=re.findall(r'\{\s*(0x[0-9a-f]+),\s*\(char \*\)(\w+)\s*\}',block)
        desc=re.search(r'char \*g_tune_desc_'+str(index)+r'\[\d+\] = \{(.*?)\};',part_data,re.S).group(1)
        descriptions=re.findall(r'\(char \*\)(\w+)',desc)
        assert len(labels)==len(descriptions)
        entries=','.join('{'+f'{int(flags,0)},{label_values[label]},{message_labels[help_name]-message_labels["g_gtmain_pitmenu_locale_text_bank"]}'+'}' for (flags,label),help_name in zip(labels,descriptions))
        part_defs.append('{'+f'{category},{message_labels[title_names[index]]-message_labels["g_gtmain_pitmenu_locale_text_bank"]},{preview_ids[index]},'+'{'+entries+'}}')
    write_changed(out/'owned_part_labels.hpp','const OwnedDefinition owned_definitions[]={\n'+',\n'.join(part_defs)+'\n};\n')
    groups=[];first=0
    for group in range(4):
        slots=re.search(r'struct PartSlotPair g_tune_slots_'+str(group)+r'\[\d+\] = \{(.*?)\};',part_data,re.S).group(1)
        names=re.findall(r'\(char \*\)(\w+)',slots)
        helps=re.search(r'char \*g_tune_help_'+str(group)+r'\[\d+\] = \{(.*?)\};',part_data,re.S).group(1)
        helps=re.findall(r'\(char \*\)(\w+)',helps)
        menu=re.search(r'struct TuneGroupMenu g_tune_group_'+str(group)+r' = \{[^}]*\(char \*\)(\w+),[^}]*?(0x[0-9a-f]+)\s*\};',part_data).groups()
        assert len(names)==len(helps)
        rows=','.join('{'+f'{first+i},{label_values[name]},{message_labels[helps[i]]-message_labels["g_gtmain_pitmenu_locale_text_bank"]}'+'}' for i,name in enumerate(names))
        groups.append('{'+f'{label_values[menu[0]]},{int(menu[1],0)>>8},'+'{'+rows+'}}');first+=len(names)
    write_changed(out/'parts_group_labels.hpp','const PartsGroupDefinition parts_groups[]={\n'+',\n'.join(groups)+'\n};\n'+f'constexpr unsigned parts_group_help={message_labels["g_gtmain_us_str_change_parts_help"]-message_labels["g_gtmain_pitmenu_locale_text_bank"]};\n')
    preview_block=re.search(r'TuneMenuSpriteInfo g_gtmain_tune_part_preview_sprites\[12\] = \{(.*?)\n\};',part_data,re.S).group(1)
    preview_rows=re.findall(r'\{\s*(0x[0-9a-f]+),\s*(0x[0-9a-f]+),\s*\{[^}]*\},\s*(0x[0-9a-f]+),\s*(0x[0-9a-f]+)\s*\}',preview_block)
    assert len(preview_rows)==12
    write_changed(out/'owned_part_previews.hpp','constexpr OwnedPreview owned_previews[]={\n'+',\n'.join('{'+f'{page},{wh}u,{uv}u'+'}' for used,page,wh,uv in preview_rows)+'\n};\n')
    icon_code=(ROOT/'src/GTMAIN/tune_icon_menu_draw.c').read_text()
    icon_code=re.sub(r'__asm__\s*\(""[^;]*\);','',icon_code)
    for old,new in setup_draw_map.items():icon_code=re.sub(r'\b'+old+r'\b',new,icon_code)
    write_changed(out/'setup_draw_category_icons.c',icon_code)
    help_code=(ROOT/'src/GTMAIN/centered_text.c').read_text().split('#include "scroll_menu.h"')[0]
    for old,new in {**setup_draw_map,'tune_help_text_draw':'native_setup_draw_help'}.items():help_code=re.sub(r'\b'+old+r'\b',new,help_code)
    write_changed(out/'setup_draw_help.c',help_code)
    write_changed(out/'setup_help_labels.hpp','\n'.join(f'constexpr unsigned setup_help_{name}={message_labels[name]-message_labels["g_gtmain_pitmenu_locale_text_bank"]};' for name in ['g_gtmain_us_str_tune_setup_help','g_tune_txt_800766D0'])+'\n')
    write_changed(out/'setup_labels.hpp','\n'.join(f'constexpr unsigned setup_offset_{name}={label_values[name]};' for name in ['g_tune_txt_80076F70','g_gtmain_str_ordinal_1st_base'])+'\n')
    for unit in ['setting_slider_list_draw','setting_slider_row_draw','tune_value_draw','tune_number_sprite_draw','draw_arrow_up','draw_arrow_down','setup_page_draw','setup_row_pair_draw','setup_row_single_draw','setup_row_gears_draw','setup_row_set_color','fixed_number_text_width','draw_fixed_number_text']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        code=re.sub(r'__asm__\s*\(""[^;]*\);','',code)
        code=re.sub(r'asm\(.*?\);','',code,flags=re.S).replace('__inline__','__inline')
        for old,new in setup_draw_map.items():code=re.sub(r'\b'+old+r'\b',new,code)
        write_changed(out/f'setup_draw_{unit}.c',code)
    write_changed(out/'setup_draw_icons.c','#define GTMAIN_FRONT_ICONS\n'+(ROOT/'src/GTOS/gtos_icon_table.c').read_text().replace('k_gtos_frontend_icon_table','native_setup_draw_icons'))
    for unit in ['tune_icon_menu_input','setup_page_select','menu_step_cursor']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        for name in ['tune_icon_menu_input','setup_page_select','menu_step_cursor','menu_play_sfx_gtmain']:
            code=re.sub(r'\b'+name+r'\b','native_setup_navigation_'+name,code)
        write_changed(out/f'setup_navigation_{unit}.c',code)
        write_changed(out/f'parts_navigation_{unit}.c',code.replace('native_setup_navigation_','native_parts_navigation_'))
    detail_names=['tune_details_draw','tune_details_input','tune_details_row_draw','g_gtmain_race_entries',
        'g_gtmain_car_specs','k_gtmain_drivetrain_label_table','g_gtmain_champ_points','k_gtmain_podium_rank_color_table',
        'blink_phase','g_gtmain_pit_menu_status','g_gtmain_loc_string_block','g_gtmain_us_language_index',
        'g_gtmain_menu_runner_ptr','menu_bgm_poll','menu_play_sfx_gtmain','car_name_by_index','car_measure_dyno',
        'draw_text_fixed_pitch','crt_sprintf_gtos_alias','crt_strlen']
    for unit in ['tune_details_input','tune_details_draw','tune_details_row_draw']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        code=re.sub(r'__asm__\s*\(""[^;]*\);','',code)
        code=code.replace('char g_gtmain_loc_string_block[]','char *g_gtmain_loc_string_block')
        mappings={'font_set_face':'bmp_font_select','font_set_tint':'bmp_font_set_color',
            'draw_spaced_text':'draw_text_kerned','draw_rect_outline':'add_rect_outline',
            'menu_palette_color_gtmain':'native_results_menu_palette_color_gtmain','menu_gray_color':'pack_gray_rgb'}
        for old,new in mappings.items():code=re.sub(r'\b'+old+r'\b',new,code)
        code='\n'.join('#define '+name+' native_pit_details_'+name for name in detail_names)+'\n'+code
        write_changed(out/f'pit_{unit}.c',code)
    code=(ROOT/'src/GTMAIN/championship_standings_draw.c').read_text()
    for name in ['draw_championship_standings','g_gtmain_champ_place_points','g_gtmain_champ_standings_head',
                 'car_name_by_index','font_set_face','font_set_tint','font_string_width','font_print_string','crt_sprintf_gtos_alias']:
        code=re.sub(r'\b'+name+r'\b','native_champ_table_'+name,code)
    write_changed(out/'championship_table_draw.c',code)
    # championship_result_draw (US): standings page, result banner, REPLAY/NEXT
    # boxes and footer bar, drawn over the live race by championship_draw.
    # Fonts and the standings rows reuse the championship_table adapter; the
    # call sites below go through adapter wrappers that only add the PC
    # widescreen anchor of each group (championship_table.cpp).
    result_units={
        'championship_result_draw':{'draw_championship_standings':'native_champ_result_standings_anchored',
            'draw_race_standings':'native_champ_result_race_standings_anchored'},
        'result_banner':{'draw_caption':'native_champ_result_banner_caption','draw_rect_poly':'native_champ_result_banner_rect'},
        'two_choice_boxes':{'draw_choice_box':'native_champ_result_choice_box_anchored',
            'k_gtmain_footer_choice_left_rect':'native_champ_finish_k_gtmain_footer_choice_left_rect',
            'k_gtmain_footer_choice_right_rect':'native_champ_finish_k_gtmain_footer_choice_right_rect'},
        'choice_box':{'draw_rect_poly':'add_rect_f4','draw_rect_outline':'add_rect_outline'},
        'choice_box_blink':{},
        'caption':{},
        # Page 0 (race standings) and the Arcade results page (arcade_draw
        # finish phases 8/9: standings, banner, footer bar). arcade_draw's
        # in-race HUD branch is RaceHud; the adapter only calls it for 8/9.
        'race_standings_draw':{'car_name_by_index':'native_champ_table_car_name_by_index',
            'crt_sprintf_gtos_alias':'native_champ_table_crt_sprintf_gtos_alias'},
        'format_race_time':{'crt_sprintf_gtos_alias':'native_champ_table_crt_sprintf_gtos_alias'},
        'arcade_draw':{'draw_race_standings':'native_champ_result_race_standings_anchored',
            **{name:'native_arcade_result_'+name for name in ['arcade_draw','g_gtmain_ot_cur_prio2_hud','g_gtmain_finish_phase',
                'g_gtmain_finish_phase_timer','g_gtmain_active_stage_phase','draw_lap_time_banner','draw_race_times',
                'draw_race_hud','draw_championship_start_caption']}},
    }
    result_names=['championship_result_draw','draw_race_standings','draw_result_banner','draw_two_choice_boxes',
        'draw_choice_footer_bar','draw_choice_box','choice_box_blink_color','draw_caption','g_gtmain_finish_phase_timer',
        'g_gtmain_loc_string_block','g_gtmain_footer_choice_index','g_gtmain_footer_choice_blink',
        'k_gtmain_result_banner_top_rect','k_gtmain_result_banner_sub_rect','g_gtmain_race_caption_labels',
        'g_gtmain_race_caption_text_base','g_gtmain_champ_place_points','g_gtmain_race_order_list_head',
        'g_gtmain_champ_standings_head','g_gtmain_eu_hud_locale_text_bank','font_set_spacing_us','font_draw_mono_string',
        'format_race_time','crt_strcpy']
    for unit,redirects in result_units.items():
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        code=code.replace('extern char g_gtmain_loc_string_block[];','extern char *g_gtmain_loc_string_block;')
        code=code.replace('extern char g_gtmain_eu_hud_locale_text_bank[];','extern char *g_gtmain_eu_hud_locale_text_bank;')
        for old,new in redirects.items():code=re.sub(r'(?<!native_arcade_result_)\b'+old+r'\b',new,code)
        for name in ['font_set_face','font_set_tint','font_string_width','font_print_string']:
            code=re.sub(r'\b'+name+r'\b','native_champ_table_'+name,code)
        for name in result_names:code=re.sub(r'(?<!native_champ_result_)\b'+name+r'\b','native_champ_result_'+name,code)
        write_changed(out/f'champ_result_{unit}.c',code)
    finish_names=['g_gtmain_finish_phase_timer','g_gtmain_finish_phase','g_gtmain_session_exit_code',
        'g_gtmain_mirror_render_enable','replay_mode','frame_rate','finish_input_recording','snapshot_race_standings',
        'sort_championship_standings','choice_box_update_input','choice_box_confirm_pressed','championship_finish_update',
        'g_gtmain_footer_choice_index','g_gtmain_footer_choice_blink','k_gtmain_footer_choice_left_rect',
        'k_gtmain_footer_choice_right_rect','k_gtmain_footer_backdrop_rect','k_gtmain_transmission_left_rect',
        'k_gtmain_transmission_right_rect','draw_rect_poly','draw_choice_footer_bar','choice_box_reset',
        'g_gtmain_p1_pad_pressed','play_race_sfx','g_gtmain_car0_trans_mode','choice_box_init_transmission']
    for unit in ['championship_finish_update','choice_box_input']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        code=re.sub(r'asm\(.*?\);','',code,flags=re.S)
        for name in finish_names:code=re.sub(r'\b'+name+r'\b','native_champ_finish_'+name,code)
        write_changed(out/f'champ_finish_{unit}.c',code)
    grid_names=['race_grid_draw','race_grid_update','g_gtmain_race_grid_menu_screen','g_gtmain_race_entries',
        'g_gtmain_quick_menu_car_yaw','g_gtmain_quick_menu_show_car_flag','g_gtmain_menu_runner_ptr',
        'spin_quick_menu_car','menu_bgm_poll','menu_play_sfx_gtmain','car_name_by_index','draw_car_preview',
        'scroll_menu_input','menu_step_cursor']
    for unit in ['race_grid_draw','race_grid_update','scroll_menu_input','menu_step_cursor']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        code=re.sub(r'__asm__\("\$\d+"\)','',code)
        code=re.sub(r'__asm__\s*\(""[^;]*\);','',code)
        code=re.sub(r'asm\(.*?\);','',code,flags=re.S)
        mappings={'font_set_face':'bmp_font_select','font_set_mode':'font_set_code','font_set_tint':'bmp_font_set_color',
            'font_text_width_spaced_gtos_us':'font_text_width_spaced','draw_spaced_text':'draw_text_kerned',
            'menu_palette_color_gtmain':'native_results_menu_palette_color_gtmain','menu_gray_color':'pack_gray_rgb',
            'menu_pulse_channel_gtmain':'menu_pulse_channel'}
        for old,new in mappings.items():code=re.sub(r'\b'+old+r'\b',new,code)
        # Macros also rename the declarations in the unmodified original headers.
        code='\n'.join('#define '+name+' native_grid_'+name for name in grid_names)+'\n'+code
        write_changed(out/f'gtmain_grid_{unit}.c',code)
    name_map={'gtmain_keyboard_state_init':'native_name_init','keyboard_input':'native_name_input',
        'keyboard_grid_char_gtmain':'native_name_grid_char','keyboard_grid_char':'native_name_grid_char',
        'keyboard_draw':'native_name_draw','keyboard_draw_field_fixed':'native_name_draw_fixed','keyboard_draw_field_var':'native_name_draw_var',
        'g_gtmain_keyboard_char_measure_buf':'native_name_measure','g_gtmain_kb_measure_char_buf':'native_name_measure',
        'g_gtmain_us_str_end_menu_base':'native_name_end_text','menu_step_cursor':'menu_step_value',
        'menu_play_sfx_gtmain':'menu_play_sfx','font_string_width':'font_string_width_gtos'}
    for folder,unit in [('GTMAIN','keyboard_state_init'),('GTMAIN','keyboard_input'),
                        ('GTOS','keyboard_draw'),('GTOS','keyboard_draw_field_fixed'),('GTOS','keyboard_draw_field_var')]:
        code=(ROOT/f'src/{folder}/{unit}.c').read_text()
        code=code.replace('static int keyboard_grid_char_gtmain','int keyboard_grid_char_gtmain')
        code=re.sub(r'__asm__\s*\(""[^;]*\);','',code)
        code=re.sub(r'asm\(.*?\);','',code,flags=re.S)
        code=code.replace('char g_gtmain_us_str_end_menu_base[]','char *g_gtmain_us_str_end_menu_base')
        for old,new in name_map.items():code=re.sub(r'\b'+old+r'\b',new,code)
        code=code.replace('"native_name_input.h"','"keyboard_input.h"')
        write_changed(out/f'gtmain_name_{unit}.c',code)
    result_names=['g_gtmain_menu_work_area','g_gtmain_menu_runner_ptr','name_entry_screen',
        'g_gtmain_menu_exit_screen_desc','result_update','vs_result_update','speed_test_result_update','result_animate','result_spin_car',
        'menu_bgm_poll','menu_bgm_play','result_start_music','menu_play_sfx_gtmain','menu_stack_push','scroll_menu_clamp_window',
        'scroll_menu_set_selected_gtmain','scroll_menu_sync_previous_gtmain','scroll_menu_input','menu_step_cursor']
    def result_symbols(source):
        for name in result_names:source=re.sub(r'\b'+name+r'\b','native_results_'+name,source)
        return source
    header=(ROOT/'src/GTMAIN/result_menu.h').read_text()
    header=header.replace('extern char g_gtmain_menu_work_area[];','extern char *g_gtmain_menu_work_area;')
    write_changed(out/'result_menu_native.h',result_symbols(header))
    for unit in ['result_start_music','result_update','vs_result_update','speed_test_result_update','result_animate','result_spin_car','scroll_menu_clamp_window',
                 'scroll_menu_set_selected','scroll_menu_sync_previous','scroll_menu_input','menu_step_cursor']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        code=re.sub(r'#define NAME_ENTRY_SCREEN_ADDRESS .*?\n', '#define NAME_ENTRY_SCREEN_ADDRESS ((int)&name_entry_screen)\n',code)
        code=re.sub(r'__asm__\("\$\d+"\)','',code)
        code=re.sub(r'__asm__\s*\(""[^;]*\);','',code)
        code=re.sub(r'asm\(.*?\);','',code,flags=re.S)
        code=code.replace('#include "result_menu.h"','#include "result_menu_native.h"')
        code=code.replace('extern char g_gtmain_menu_work_area[0x1f000];','extern char *g_gtmain_menu_work_area;')
        if re.search(r'\b(?:asm|__asm__)\s*\(',code):raise ValueError('Unported result assembly '+unit)
        write_changed(out/f'gtmain_results_{unit}.c',result_symbols(code))
    draw_map={'font_set_face':'bmp_font_select','font_set_mode':'font_set_code','font_set_tint':'bmp_font_set_color',
        'font_string_width':'font_string_width_gtos','font_print_string':'bmp_font_draw_string',
        'draw_spaced_text':'draw_text_kerned','font_text_width_spaced_gtos_us':'font_text_width_spaced',
        'menu_gray_color':'pack_gray_rgb','crt_sprintf_gtos_alias':'sprintf','crt_strcpy':'strcpy'}
    prize_names=['prize_result_update','prize_result_draw_west','g_gtmain_championship_congrats_screen','g_gtmain_menu_exit_screen_desc',
        'g_gtmain_menu_runner_ptr','g_gtmain_menu_work_area','g_gtmain_us_menu_work_area','menu_stack_push','menu_play_sfx_gtmain','menu_bgm_poll',
        'machine_get_setup','machine_get_screen','g_gtmain_west_prize_rank_ptrs','k_gtmain_west_credit_color_ids','k_gtmain_west_podium_color_table',
        'g_gtmain_str_press_any_button','g_gtmain_str_total_credits','g_gtmain_str_pole_position','g_gtmain_loc_string_block',
        'g_gtmain_str_ordinal_1st_base','credit_amount_colors','g_gtmain_prize_credit_color_index','draw_text_slide_in','draw_credit_amount',
        'format_credit_amount','fixed_number_text_width','draw_fixed_number_text','menu_pulse_color','k_gtmain_gray_pulse_rgb','pulse_phase']
    prize_pointers=['g_gtmain_menu_work_area','g_gtmain_us_menu_work_area','g_gtmain_str_press_any_button','g_gtmain_str_total_credits',
        'g_gtmain_str_pole_position','g_gtmain_loc_string_block','g_gtmain_str_ordinal_1st_base']
    for unit in ['prize_result_update','prize_result_draw_west','text_slide_in','credit_amount','format_credit_amount','fixed_number_text_width','draw_fixed_number_text','menu_pulse_color']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        code=re.sub(r'asm\(.*?\);','',code,flags=re.S)
        if unit=='text_slide_in':code=re.sub(r'char \*g_gtmain_west_prize_rank_ptrs\[7\] = \{.*?\};','extern char *g_gtmain_west_prize_rank_ptrs[7];',code,flags=re.S)
        for name in prize_pointers:code=code.replace('char '+name+'[]','char *'+name)
        for old,new in {**draw_map,'menu_palette_color_gtmain':'native_results_menu_palette_color_gtmain'}.items():code=re.sub(r'\b'+old+r'\b',new,code)
        for name in prize_names:code=re.sub(r'\b'+name+r'\b','native_prize_'+name,code)
        if unit=='prize_result_update':code='#include "machine_get.h"\nextern struct GTScreenDescriptor native_prize_machine_get_screen;\nvoid native_prize_machine_get_setup(MachineGetState*,int,struct GTScreenDescriptor*,int,int);\n'+code
        write_changed(out/f'prize_{unit}.c',code)
    write_changed(out/'prize_labels.hpp','\n'.join(f'constexpr unsigned prize_offset_{name}={label_values[name]};' for name in ['g_gtmain_str_congratulations','g_gtmain_str_press_any_button','g_gtmain_str_total_credits','g_gtmain_str_pole_position','g_gtmain_str_ordinal_1st_base'])+'\n')
    champion=(ROOT/'src/GTMAIN/prize_and_champion_screens.c').read_text()
    champion=champion[champion.index('extern char g_gtmain_menu_exit_screen_desc[];'):champion.index('typedef struct {\n    short vx;')]
    champion='extern char *g_gtmain_loc_string_block;\n'+champion
    champion=champion.replace('char g_gtmain_menu_work_area[]','char *g_gtmain_menu_work_area')
    # This extern precedes the selected source section in the original unit.
    champion='extern char *g_gtmain_menu_work_area;\n'+champion
    for old,new in {**draw_map,'draw_text_slide_in':'native_prize_draw_text_slide_in','menu_pulse_color':'native_prize_menu_pulse_color'}.items():champion=re.sub(r'\b'+old+r'\b',new,champion)
    for name in ['g_gtmain_menu_exit_screen_desc','g_gtmain_menu_runner_ptr','g_gtmain_menu_work_area','g_gtmain_loc_string_block',
        'menu_stack_push','menu_play_sfx_gtmain','menu_bgm_poll','spin_object_update','spin_object_draw','draw_vertical_gradient',
        'machine_get_setup','machine_get_screen','k_gtmain_podium_rank_color_table','g_gtmain_car_staging_buf_0','series_champion_update','series_champion_draw']:
        champion=re.sub(r'\b'+name+r'\b','native_champ_'+name,champion)
    champion='#include "machine_get.h"\nextern struct GTScreenDescriptor native_champ_machine_get_screen;\nvoid native_champ_machine_get_setup(MachineGetState*,int,struct GTScreenDescriptor*,int,int);\n'+champion
    write_changed(out/'champion_screen.c',champion)
    for unit in ['machine_get_update','machine_get_draw']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        for name in ['g_gtmain_loc_string_block','g_gtmain_str_press_any_button']:code=code.replace('char '+name+'[]','char *'+name)
        for old,new in {**draw_map,'menu_palette_color_gtmain':'native_results_menu_palette_color_gtmain','menu_pulse_color':'native_prize_menu_pulse_color'}.items():code=re.sub(r'\b'+old+r'\b',new,code)
        for name in ['machine_get_update','machine_get_draw','machine_get_state','g_gtmain_menu_runner_ptr','menu_stack_push','menu_play_sfx_gtmain','menu_bgm_stop','menu_bgm_poll',
            'g_gtmain_loc_string_block','g_gtmain_str_press_any_button','k_gtmain_machine_get_flash_colors']:code=re.sub(r'\b'+name+r'\b','native_award_'+name,code)
        code='#include "machine_get.h"\nextern MachineGetState *native_award_machine_get_state;\n'+code
        write_changed(out/f'award_{unit}.c',code)
    draw_names=['result_screen_draw','vs_result_draw','speed_test_result_draw','g_gtmain_loc_string_block','g_gtmain_str_total_time','result_draw_time_row','result_draw_names','draw_text_slide_in_fast',
        'menu_palette_color_gtmain','menu_layout_find','format_race_time','draw_car_preview',
        'g_gtmain_str_results_title','g_gtmain_west_rank_ordinal_ptrs','k_gtmain_podium_rank_color_table',
        'g_gtmain_us_result_lap_color_index','g_gtmain_us_str_lap_caption','g_gtmain_us_str_new_record_caption']
    for unit in ['result_screen','vs_result_draw','speed_test_result_screen','result_time_row','result_draw_names','text_slide_in_fast','menu_layout_find','format_race_time','menu_palette_color']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        if unit=='speed_test_result_screen':code=code[:code.index('int speed_test_result_init(void)')]
        if unit=='result_screen':
            code=code[:code.index('int result_screen_init(void)')]
            code=re.sub(r'char \*g_gtmain_west_rank_ordinal_ptrs\[6\] = \{.*?\};','extern char *g_gtmain_west_rank_ordinal_ptrs[6];',code,flags=re.S)
        if unit=='menu_palette_color':code=code[code.index('static unsigned char k_gtmain_ui_color_palette_rgb'):]
        code=re.sub(r'asm\(.*?\);','',code,flags=re.S)
        code=code.replace('#include "result_menu.h"','#include "result_menu_native.h"')
        for name in ['g_gtmain_str_results_title','g_gtmain_us_str_lap_caption','g_gtmain_us_str_new_record_caption','g_gtmain_str_total_time','g_gtmain_loc_string_block']:
            code=code.replace('char '+name+'[]','char *'+name)
        code=re.sub(r'(?:char \*|int |void )crt_(?:sprintf_gtos_alias|strcpy)\([^;]+;','',code)
        for old,new in draw_map.items():code=re.sub(r'\b'+old+r'\b',new,code)
        for name in draw_names:code=re.sub(r'\b'+name+r'\b','native_results_'+name,code)
        write_changed(out/f'gtmain_results_draw_{unit}.c','#include <stdio.h>\n#include <string.h>\n'+result_symbols(code))
    for unit in ['tab_bar_input','scroll_menu_input','menu_step_cursor','scroll_menu_clamp_window']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        code=re.sub(r'__asm__\("\$\d+"\)','',code)
        code=re.sub(r'__asm__\s*\(""[^;]*\);','',code)
        code=re.sub(r'asm\(.*?\);','',code,flags=re.S)
        for name in ['tab_bar_input','scroll_menu_input','menu_step_cursor','scroll_menu_clamp_window','menu_play_sfx_gtmain','play_sfx_pan_west']:
            code=re.sub(r'\b'+name+r'\b','native_rank_'+name,code)
        write_changed(out/f'gtmain_rank_{unit}.c',code)
    for unit in ['challenge_records','challenge_records_screen','scroll_menu_input','menu_step_cursor','scroll_menu_clamp_window','backdrop']:
        code=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        if unit=='challenge_records_screen':code=code.split('int challenge_records_init(void)')[0]
        for name in ['g_gtmain_menu_work_area','g_gtos_frontend_scroll_state']:
            code=code.replace('extern char '+name+'[];', 'extern char *'+name+';')
        code=re.sub(r'__asm__\("\$\d+"\)','',code)
        code=re.sub(r'__asm__\s*\(""[^;]*\);','',code)
        code=re.sub(r'asm\(.*?\);','',code,flags=re.S)
        code=code.replace('font_set_mode','font_set_code')
        for name in ['challenge_records_update','challenge_records_draw','scroll_menu_input','menu_step_cursor','scroll_menu_clamp_window','menu_play_sfx_gtmain','menu_bgm_poll','g_gtmain_menu_runner_ptr','g_gtmain_menu_work_area','g_gtmain_quick_menu_kind','g_gtos_frontend_scroll_state','draw_record_row','draw_backdrop','draw_vertical_gradient']:
            code=re.sub(r'\b'+name+r'\b','native_speed_list_'+name,code)
        write_changed(out/f'gtmain_speed_list_{unit}.c',code)
    code=(ROOT/'src/GTMAIN/draw_record_row.c').read_text()
    code=code.replace('extern char g_gtmain_str_no_entry[];','extern char *native_records_no_entry;')
    code=code.replace('extern char g_gtmain_fmt_speed_kmh[];','extern char *native_records_speed_format;')
    code=code.replace('int crt_sprintf_gtos_alias();','')
    record_map={**draw_map,'draw_rect_poly':'add_rect_f4','add_tpage_prim':'add_draw_mode',
        'draw_record_row':'native_records_draw_row','car_name_by_index':'native_records_car_name',
        'menu_palette_color_gtmain':'native_results_menu_palette_color_gtmain','format_race_time':'native_results_format_race_time',
        'g_gtmain_str_no_entry':'native_records_no_entry','g_gtmain_fmt_speed_kmh':'native_records_speed_format'}
    for old,new in record_map.items():code=re.sub(r'\b'+old+r'\b',new,code)
    write_changed(out/'gtmain_records_draw_row.c','#include <stdio.h>\n'+code)
    code=(ROOT/'src/GTMAIN/tab_bar_input.c').read_text()
    for name in ['tab_bar_input','play_sfx_pan_west']:
        code=re.sub(r'\b'+name+r'\b','native_free_'+name,code)
    write_changed(out/'gtmain_free_tab_bar_input.c',code)
    code=(ROOT/'src/GTMAIN/record_time.c').read_text()
    for old,new in {**draw_map,'draw_rect_outline':'add_rect_outline','menu_palette_color_gtmain':'native_results_menu_palette_color_gtmain','draw_record_time':'native_free_draw_record_time','draw_record_row':'native_free_draw_record_row'}.items():
        code=re.sub(r'\b'+old+r'\b',new,code)
    write_changed(out/'gtmain_free_record_time.c',code)
    write_changed(out/'free_run_labels.hpp','\n'.join(f'inline constexpr unsigned free_run_offset_{name}={label_values[name]};' for name in ['g_gtmain_str_menu_records','g_gtmain_str_total_time_2'])+'\n')
    write_changed(out/'record_labels.hpp','\n'.join(f'inline constexpr unsigned record_offset_{name}={label_values[name]};' for name in ['g_gtmain_str_no_entry','g_gtmain_fmt_speed_kmh'])+'\n')
    source=source.replace('__attribute__((aligned(4)))','')
    source=re.sub(r'asm\(.*?\);','',source,flags=re.S)
    source=source.replace('extern char k_gtos_clear_info_hdr_sprites[];', '#define k_gtos_clear_info_hdr_sprites ((char *)(s_clear_hdr_sprites_west + 1))')
    source=source.replace('extern unsigned char g_gtos_arcade_clear_badges[][4];', 'extern unsigned char g_gtmain_arcade_records_bss[];\n#define g_gtos_arcade_clear_badges ((unsigned char (*)[4])(g_gtmain_arcade_records_bss+2300))')
    source=source.replace('#include "menu_command.h"','extern signed char native_course_command;')
    source=source.replace('g_gtos_menu_cmd.command','native_course_command')
    for name in ['k_gtos_jp_bonus_locked_qmark_str','k_gtos_jp_bonus_ending_movie_label','k_gtos_jp_bonus_gt_hifi_label']:
        source=source.replace('char '+name+'[]','char *'+name)
    write_changed(out/'gtos_clear_info_course_card.c',source)

    source=(ROOT/'src/GTOS/battle_2p_update_player.c').read_text()
    source=re.sub(r'__asm__\s*\(""[^;]*\);','',source)
    source=re.sub(r'\bg_gtos_\w+\b',lambda m:'native_battle_'+m.group(),source)
    for name in ['battle_2p_update_player','battle_2p_init_player_cars','carcade_poll_player_load',
            'carcade_upload_car_step','carcade_cancel_player_load','machine_load_image','machine_bind_banner_slot',
            'carcade_select_car_slot','arcade_car_color_count']:
        source=re.sub(r'\b'+name+r'\b','native_battle_'+name,source)
    write_changed(out/'gtos_battle_2p_update_player.c',source)

    for unit in ['machine_select_enter','machine_select_update','machine_select_draw','draw_car_stat_bars','draw_text_spaced','draw_car_badge']:
        source=(ROOT / f'src/GTOS/{unit}.c').read_text()
        if unit=='draw_car_badge':
            for decl in [r'TextureSprite g_gtos_arcade_maker_logo_sprites\[21\]',r'unsigned char k_gtos_arcade_maker_car_counts\[12\]',r'char g_gtos_arcade_car_spec_table\[400\]']:
                source=re.sub('('+decl+r') = \{.*?\};',r'extern \1;',source,flags=re.S)
            source=re.sub(r'asm\(.*?\);','',source,flags=re.S)
            for member in ['f0','f1']:
                source=source.replace(f'k_gtos_arcade_car_badge_base[g_gtos_menu_cmd_maker_p1[a3]][a1->{member}].f9',f'((unsigned char)g_gtos_arcade_car_spec_table[g_gtos_menu_cmd_maker_p1[a3]*40+a1->{member}*10+1])')
        if unit=='machine_select_enter':
            source=source.replace('extern char g_gtos_car_spec_sprite_idx_04;','extern char g_gtos_arcade_car_spec_table[400];')
            source=source.replace('extern char g_gtos_car_spec_sprite_idx_06;','')
            source=source.replace('g_gtos_car_spec_sprite_idx_04 =','g_gtos_arcade_car_spec_table[40] =').replace('g_gtos_car_spec_sprite_idx_06 =','g_gtos_arcade_car_spec_table[60] =')
        for name in ['g_gtos_us_car_stat_labels','g_gtos_us_change_color_label','k_gtos_str_ps_unit_jp','k_gtos_jp_car_class_label','k_gtos_jp_record_total_label','g_gtos_us_no_records_label','k_gtos_jp_bonus_locked_qmark_str','k_gtos_jp_bonus_ending_movie_label','k_gtos_jp_bonus_gt_hifi_label','g_opt_title_str']:
            source=source.replace('char '+name+'[]','char *'+name)
        source=source.replace('const char char_text[2]', 'char char_text[2]')
        source=re.sub(r'__asm__\("\$\d+"\)','',source)
        source=re.sub(r'__asm__\s*(?:volatile\s*)?\(\s*""[^;]*\);','',source)
        source=source.replace('__attribute__((aligned(4)))','').replace('__inline__','__inline')
        if re.search(r'\b(?:asm|__asm__)\s*\(',source):raise ValueError(f'Unported assembly in {unit}')
        write_changed(out/f'gtos_{unit}.c',source)

    for unit in ['battle_2p_select_draw','battle_2p_maker_draw']:
        source=(ROOT/f'src/GTOS/{unit}.c').read_text().replace('__attribute__((aligned(4)))','')
        if unit=='battle_2p_select_draw':
            for name in ['g_gtos_2p_maker_menu_p1','g_gtos_2p_maker_menu_p2','g_gtos_handling_choice_p1','g_gtos_handling_choice_p2',
                    'g_gtos_gear_choice_p1','g_gtos_gear_choice_p2','g_gtos_car_sel_p1_stats','g_gtos_car_sel_p2_stats']:
                source=source.replace('char '+name+'[]','char *'+name)
            for name in ['g_gtos_2p_car_list_p1','g_gtos_2p_car_list_p2']:
                source=source.replace('struct MenuList '+name+';','struct MenuList *'+name+';').replace('&'+name,name)
        else:
            source=source.replace('extern TextureSprite g_gtos_arcade_maker_sprites_us[12];','extern TextureSprite *g_gtos_arcade_maker_sprites_us;')
        source=re.sub(r'\bg_gtos_\w+\b',lambda m:'native_battle_draw_'+m.group(),source)
        for name in ['battle_2p_select_draw','battle_2p_maker_draw','draw_player_car','draw_machine_card_overlay']:
            source=re.sub(r'\b'+name+r'\b','native_battle_'+name,source)
        write_changed(out/f'gtos_{unit}.c',source)
    source=(out/'gtos_draw_car_badge.c').read_text().split('struct Info {',1)[1]
    source='struct Info {'+source
    source=source.replace('draw_machine_card_overlay','native_battle_draw_machine_card_overlay')
    source=source.replace('g_gtos_menu_cmd_maker_p1','native_battle_g_gtos_menu_cmd_maker_p1').replace('g_gtos_car_sel_step_p1','native_battle_g_gtos_car_sel_step_p1')
    write_changed(out/'gtos_battle_card_overlay.c','extern char g_gtos_arcade_car_spec_table[400];\n'+source)

    for unit in ['course_select_enter','course_select_update','course_select_draw','course_draw_card','course_draw_record_row','format_lap_time']:
        source=(ROOT/f'src/GTOS/{unit}.c').read_text()
        for kind in ['normal','hifi']:
            source=source.replace(f'g_gtos_course_movie_ids_{kind}_jp',f'g_gtos_course_movie_ids_{kind}_west')
            source=source.replace(f'g_gtos_course_list_{kind}_jp',f'g_gtos_course_list_{kind}_west')
        source=source.replace('extern char g_gtos_course_unlock_flags_west[];','')
        source=source.replace('(unsigned char *)g_gtos_course_unlock_flags_west','(unsigned char *)(g_gtos_course_list_normal_west.items + 48)')
        source=source.replace('g_gtos_main_menu_dest_id','g_gtos_menu_cmd_mode')
        source=source.replace('#include "menu_command.h"','extern signed char native_course_command;')
        source=source.replace('g_gtos_menu_cmd.command','native_course_command')
        source=source.replace('__asm__("andi %0, %1, 1" : "=&r"(p) : "r"(sum));','p = sum & 1;')
        for name in ['k_gtos_jp_record_total_label','g_gtos_us_no_records_label']:
            source=source.replace('char '+name+'[]','char *'+name)
        if unit=='format_lap_time':
            source=source.replace('char *crt_strcpy(char *, char *);','#include <string.h>\n#include <stdio.h>')
            source=source.replace('void crt_sprintf_gtos_alias(char *, char *, ...);','')
            source=source.replace('crt_strcpy','strcpy').replace('crt_sprintf_gtos_alias','sprintf')
        if re.search(r'\b(?:asm|__asm__)\s*\(',source):raise ValueError(f'Unported assembly in {unit}')
        write_changed(out/f'gtos_{unit}.c',source)
    source=(ROOT/'src/GTMAIN/update_wheel_contacts.c').read_text()
    source=re.sub(r'typedef struct \{.*?\} ContactSample;', '#include "wheel_contact_types.h"\ntypedef NativeWheelContactSample ContactSample;',source,flags=re.S)
    source=source.replace('extern short gt_sin_tbl[];', 'extern const short *gt_sin_tbl;').replace('extern short gt_cos_tbl[];', 'extern const short *gt_cos_tbl;')
    source=source.replace('#define WHEEL_QUERY(i, j) ((ContactSample *)WHEEL_QUERY_SCRATCHPAD + (j) + (i) * 4)', 'extern ContactSample *native_wheel_samples;\n#define WHEEL_QUERY(i, j) (native_wheel_samples + (j) + (i) * 4)')
    source=source.replace('register int amp __asm__("$2")', 'int amp')
    if re.search(r'\b(?:asm|__asm__)\s*\(',source):raise ValueError('Unported wheel contact assembly')
    write_changed(out/'gtmain_update_wheel_contacts.c',source)
    source=(ROOT/'src/GTMAIN/solve_wheel_suspension.c').read_text()
    source=re.sub(r'__asm__\("\$\d+"\)','',source)
    if re.search(r'\b(?:asm|__asm__)\s*\(',source):raise ValueError('Unported suspension assembly')
    write_changed(out/'gtmain_solve_wheel_suspension.c',source)
    for unit in ['atan2_short','build_euler_basis','update_car_suspensions']:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        source=re.sub(r'__asm__\("\$\d+"\)','',source)
        source=re.sub(r'__asm__\s*\(""[^;]*\);','',source)
        if unit=='atan2_short':
            source=source.replace('__asm__ volatile ("div $0, %0, %1" : : "r"(num), "r"(den));','q = num / den;')
            source=source.replace('__asm__ volatile ("mflo %0" : "=r"(q));','')
        if unit=='build_euler_basis':
            source=source.replace('extern short gt_sin_tbl[];', 'extern const short *gt_sin_tbl;').replace('extern short gt_cos_tbl[];', 'extern const short *gt_cos_tbl;')
        if unit=='update_car_suspensions':
            source=source.replace('#define SPAD ((SpadSusp *)0x1f800000)', 'static SpadSusp native_suspension_work;\n#define SPAD (&native_suspension_work)\nvoid native_set_suspension_dt(int dt) { SPAD->dt = dt; }')
            source=source.replace('extern CourseLineTbl *g_gtmain_course_line_tbl_ptr;', 'int native_pit_heading(int);')
            source=source.replace('*(int *)((char *)g_gtmain_course_line_tbl_ptr->lines[4] + off + 40)', 'native_pit_heading(off / 40)')
        if re.search(r'\b(?:asm|__asm__)\s*\(',source):raise ValueError(f'Unported physics assembly in {unit}')
        write_changed(out/f'gtmain_{unit}.c',source)
    initialization=(ROOT/'src/GTMAIN/car_init.c').read_text()
    aids=[]
    for name in ['ff','fr_mr','fr_mr','rr','awd']:
        values=re.search(r'g_gtmain_drivetrain_aid_'+name+r'\[24\] = \{(.*?)\};',initialization,re.S).group(1)
        aids.append('{'+values+'}')
    aids_source='char native_drive_aids[5][24]={'+','.join(aids)+'};\n'
    race_defaults=(ROOT/'src/GTMAIN/gtmain_race_setup.c').read_text()
    race_defaults=re.search(r'race_setup_defaults\[72\] = \{(.*?)\};',race_defaults,re.S).group(1)
    race_defaults=re.sub(r'/\*.*?\*/','',race_defaults,flags=re.S)
    race_defaults=[int(v.strip(),0) for v in race_defaults.split(',') if v.strip()]
    aids_source+='const unsigned char native_ai_drive_source[4][10]={'+','.join('{'+','.join(map(str,race_defaults[7+i*10:17+i*10]))+'}' for i in range(4))+'};\n'
    write_changed(out/'gtmain_drive_aids.c',aids_source)
    ai_init=(ROOT/'src/GTMAIN/physics_tables.c').read_text().split('void physics_init_tables(void)')[1]
    ai_init=ai_init[:ai_init.index('    if (g_gtmain_race_setup_block.tire_temperature')]
    ai_init=ai_init.replace('    physics_unpack_constants();','').replace('g_gtmain_race_setup_block','reference_ai_setup')
    write_changed(out/'reference_ai_drive_init.c','#include "race_setup.h"\nstruct RaceSetupBlock reference_ai_setup;\nvoid reference_ai_drive_init(void)'+ai_init+'}\n')
    math_source=(ROOT/'src/GTMAIN/gtmain_math_tables.c').read_text()
    octant_source=(ROOT/'src/GTMAIN/gtmain_octant.c').read_text()
    tables=[]
    for name,src in [('k_gtmain_atan_q12_table',math_source),('k_gtmain_atan2_octant_sign_mask',octant_source),('k_gtmain_atan2_octant_angle_off',octant_source)]:
        tables.append(re.search(r'(?:signed char|short) '+name+r'\[\d+\] = \{.*?\};',src,re.S).group(0))
    write_changed(out/'gtmain_atan_tables.c','\n'.join(tables)+'\n')
    for unit in ['car_update_body_pose','car_update_telemetry','update_car_body_poses']:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        source=re.sub(r'__asm__\s+volatile\s*\(""\);','',source)
        source=source.replace('extern short gt_sin_tbl[];', 'extern const short *gt_sin_tbl;').replace('extern short gt_cos_tbl[];', 'extern const short *gt_cos_tbl;')
        source=source.replace('extern int frame_rate;', 'extern volatile int frame_rate;')
        source='extern int native_physics_step_time;\n'+source
        source=source.replace('PHYS_SCRATCH->step_time','native_physics_step_time').replace('SCRATCH_STEP_TIME','native_physics_step_time')
        source=source.replace('((BodyPoseScratch *)0x1f800000)->dt','native_physics_step_time')
        if unit=='update_car_body_poses':
            source=source.replace('    if (start_countdown_seconds == 0) {\n        update_car_suspensions();\n    }', '    /* Suspension is called by the native wrapper with explicit arguments. */')
        if re.search(r'\b(?:asm|__asm__)\s*\(',source):raise ValueError(f'Unported pose assembly in {unit}')
        write_changed(out/f'gtmain_{unit}.c',source)
    steering=(ROOT/'src/GTMAIN/steer_scale_table.c').read_text()
    spring=re.search(r'const int k_gtmain_yaw_spring_stiffness_tbl\[7\] = \{(.*?)\};',steering,re.S).group(1)
    values=[int(v.strip(),0) for v in spring.split(',') if v.strip()]
    write_changed(out/'gtmain_yaw_gains.c','const int k_gtmain_yaw_spring_stiffness_tbl[7] = {'+','.join(map(str,values))+'};\nconst int k_gtmain_yaw_damping_gain_tbl[4] = {'+','.join(map(str,values[3:]))+'};\n')
    asin_table=re.search(r'short k_gtmain_asin_q12_table\[4098\] = \{.*?\};',math_source,re.S).group(0)
    write_changed(out/'gtmain_asin_table.c',asin_table+'\n')
    source=(ROOT/'src/GTMAIN/car_pose_convert.c').read_text()
    source=source.replace('a << 4','(int)((unsigned int)a * 16)').replace('b << 4','(int)((unsigned int)b * 16)').replace('c << 4','(int)((unsigned int)c * 16)')
    write_changed(out/'gtmain_car_pose_convert.c',source)
    for unit in ['car_engine_torque','car_update_gearbox','car_select_gear']:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text().replace('__inline__','__inline')
        source=source.replace('#include "car_physics.h"','#include "car_physics.h"\nextern PhysScratch native_drivetrain_scratch;')
        source=source.replace('SCRATCH_STEP_TIME','native_drivetrain_scratch.step_time').replace('PHYS_SCRATCH->','native_drivetrain_scratch.')
        write_changed(out/f'gtmain_{unit}.c',source)
    source=(ROOT/'src/GTMAIN/car_drivetrain.c').read_text()
    source=re.sub(r'^#define FMUL12.*$', '#define FMUL12(a,b) FMUL(a,b)',source,flags=re.M)
    source=re.sub(r'^#define FMUL16.*$', '#define FMUL16(a,b) FMUL_16(a,b)',source,flags=re.M)
    source=re.sub(r'\(\{ int _t = (.*?); if \(_t < 0\) _t \+= 4095; _t >> 12; \}\)',r'native_div4096(\1)',source)
    source=source.replace('((DrivetrainScratchRoot *)0x1f800000)','((DrivetrainScratchRoot *)&native_drivetrain_scratch)')
    source=source.replace('((DrivetrainScratchInput *)0x1f8001fc)','((DrivetrainScratchInput *)native_drivetrain_scratch.ctrl)')
    source=source.replace('((SpadRoot5A0 *)0x1f800000)','((SpadRoot5A0 *)&native_drivetrain_scratch)')
    source=source.replace('long long __divdi3(long long, long long);','static long long native_divdi3(long long a,long long b){return a/b;}').replace('__divdi3(', 'native_divdi3(')
    source='#include "car_physics.h"\n#include "gt_phys_math.h"\nextern PhysScratch native_drivetrain_scratch;\nstatic int native_div4096(int x){return x/4096;}\n'+source
    if '({' in source or '0x1f800' in source:raise ValueError('Unported drivetrain expression/address')
    write_changed(out/'gtmain_car_drivetrain.c',source)
    source=(ROOT/'src/GTMAIN/curve_table_lookup.c').read_text().replace('int curve_table_lookup(curve, x)\nCurveTable *curve;\nshort x;', 'int curve_table_lookup(CurveTable *curve, short x)')
    write_changed(out/'gtmain_curve_table_lookup.c',source)
    for unit in ['car_wheel_spin','car_integrate_longitudinal','car_integrate_world_velocity','car_integrate_yaw_and_lateral','car_calc_lateral_forces']:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        if unit=='car_integrate_world_velocity':
            source='#include "car_physics.h"\n'+source
            source=source.replace('#define SPAD_DT (*(int *)0x1f800000)', '#define SPAD_DT native_drivetrain_scratch.step_time')
        source=source.replace('#include "car_physics.h"','#include "car_physics.h"\n#include "gt_phys_math.h"\nextern PhysScratch native_drivetrain_scratch;')
        source=source.replace('PHYS_SCRATCH->','native_drivetrain_scratch.')
        source=source.replace('SCRATCH_STEP_TIME','native_drivetrain_scratch.step_time')
        source=re.sub(r'__asm__\("\$\d+"\)','',source)
        source=re.sub(r'__asm__\(""[^;]*\);','',source)
        source=re.sub(r'^#define DIV4096.*$', '#define DIV4096(x) ((int)(x)/4096)',source,flags=re.M)
        source=re.sub(r'^#define MUL_FX12.*$', '#define MUL_FX12(a,b) FMUL(a,b)',source,flags=re.M)
        source=re.sub(r'^#define MUL_FX16.*$', '#define MUL_FX16(a,b) FMUL_16(a,b)',source,flags=re.M)
        source=source.replace('(long long)v << 12','(long long)v * 4096').replace('v << 10','(int)((unsigned int)v * 1024)')
        if '({' in source or '__asm__' in source:raise ValueError(f'Unported longitudinal unit {unit}')
        write_changed(out/f'gtmain_{unit}.c',source)
    physics=(ROOT/'src/GTMAIN/physics_tables.c').read_text()
    setup=re.search(r'static unsigned char drag_setup\[48\] = \{(.*?)\};',physics,re.S).group(1)
    setup=[int(v.strip(),0) for v in setup.split(',') if v.strip()]
    ripple=[v*4096//100 for v in setup[19:27]]
    if len(ripple)!=8:raise ValueError('Invalid original ripple constants')
    write_changed(out/'gtmain_contact_constants.c','short surface_ripple_scale[8] = {'+','.join(map(str,ripple))+'};\n')
    grip=struct.pack('<8h',*(v*4096//100 for v in setup[27:35]))
    write_changed(out/'gtmain_surface_grip.c','char g_gtmain_surface_grip_scale_q12[16] = {'+','.join(str(v if v<128 else v-256) for v in grip)+'};\n')
    import ast
    bss=(ROOT/'src/GTOS/gtos_bss_hi.c').read_text().split('#elif')[0]
    offset=0;labels={}
    for quoted in re.findall(r'"(?:[^"\\]|\\.)*"',bss):
        line=ast.literal_eval(quoted)
        for name in ['g_gtos_us_car_stat_labels','g_gtos_us_change_color_label','k_gtos_str_ps_unit_jp','k_gtos_jp_car_class_label','k_gtos_jp_record_total_label','g_gtos_us_no_records_label','k_gtos_jp_bonus_locked_qmark_str','k_gtos_jp_bonus_ending_movie_label','k_gtos_jp_bonus_gt_hifi_label','g_opt_title_str','g_gtos_us_versus_player_labels','k_gtos_str_2p_battle_jp','k_gtos_jp_opt_sound_label','g_gtos_view_status_heading_str']:
            if name+':' in line:labels[name]=offset
        match=re.search(r'\.space\s+(\d+)',line)
        if match:offset+=int(match.group(1))
    extra_labels=['g_gtos_us_ctrl_steering_label','g_gtos_us_ctrl_gauge_sublabels','g_gtos_us_ctrl_accel_label','g_gtos_us_ctrl_brakes_label','g_gtos_us_ctrl_exit_label','g_gtos_us_ctrl_push_r_hint','k_gtos_jp_ctrl_steer_max_prompt','k_gtos_jp_ctrl_steer_opp_max_prompt']
    offset=0
    for quoted in re.findall(r'"(?:[^"\\]|\\.)*"',bss):
        line=ast.literal_eval(quoted)
        for name in extra_labels:
            if name+':' in line:labels[name]=offset
        match=re.search(r'\.space\s+(\d+)',line)
        if match:offset+=int(match.group(1))
    if len(labels)!=22:raise ValueError('Missing menu text aliases')
    write_changed(out/'gtos_machine_labels.h','\n'.join(f'#define OFFSET_{name} {value}' for name,value in labels.items())+'\n')
    car_source=(ROOT/'src/GTOS/arcade_car_table.c').read_text()
    table=re.search(r'k_gtos_arcade_maker_car_codes\[10\]\[4\] = \{(.*?)\n\};',car_source,re.S).group(1)
    codes=re.findall(r'g_mfr_car_(\w+)',table)
    if len(codes)!=40:raise ValueError('Unexpected Western race car table')
    definitions=dict(re.findall(r'const char g_mfr_car_(\w+)\[\d+\] = "([^"]+)";',car_source.split('#if defined(VERSION_US) || defined(VERSION_EU)')[-1]))
    codes=[definitions[code] for code in codes]
    course_source=(ROOT/'src/GTOS/replay_edc.c').read_text()
    tables={'native_race_car_codes':codes}
    for kind,count in [('normal',8),('hifi',3)]:
        table=re.search(r'k_gtos_course_id_strs_'+kind+r'\[\d+\] = \{(.*?)\};',course_source,re.S).group(1)
        values=re.findall(r'"([^"]+)"',table)
        if len(values)!=count:raise ValueError('Unexpected course code table')
        tables['native_race_course_codes' if kind=='normal' else 'native_race_hifi_codes']=values
    write_changed(out/'gtos_race_codes.c','\n'.join('const char* '+name+'['+str(len(values))+'] = {'+','.join('"'+v+'"' for v in values)+'};' for name,values in tables.items())+'\n')
    strides=struct.unpack('<8I',(ROOT/'pc/generated/assets/gtmain_scene_strides.bin').read_bytes())
    write_changed(out/'gtmain_scene_strides.h','static const unsigned native_scene_strides[8] = {'+','.join(map(str,strides))+'};\n')
    print(f'Prepared {len(BOOT_UNITS)} original BOOT C units and authenticated native asset arrays.')
    trig_source=(ROOT / 'src/GTOS/gtos_sincos.s').read_text()
    trig_words=[]
    for line in trig_source.splitlines():
        if re.match(r'\s*dw\s',line):
            trig_words.extend(int(x,16) for x in re.findall(r'\$([0-9a-fA-F]+)',line))
    trig=struct.unpack('<5120h',struct.pack('<'+'I'*len(trig_words),*trig_words))
    if [trig[i] for i in [0,1024,2048,3072,4096]] != [0,4096,0,-4095,0]:
        raise ValueError('Unexpected original trigonometric table')
    trig_code=['/* Original GTOS 4.12 sine table plus cosine overlap. */','const short native_gt_sin[5120] = {']
    for i in range(0,len(trig),32):trig_code.append(','.join(str(x) for x in trig[i:i+32])+',')
    trig_code.append('};')
    write_changed(out/'gtos_trig.c','\n'.join(trig_code)+'\n')


if __name__ == '__main__':
    (ROOT/'pc/generated/native').mkdir(parents=True, exist_ok=True)
    wheel_queries=(ROOT/'src/GTMAIN/build_wheel_surface_queries.c').read_text()
    wheel_queries='extern unsigned char reference_wheel_query_storage[];\n'+wheel_queries
    wheel_queries=wheel_queries.replace('build_wheel_surface_queries(', 'reference_build_wheel_surface_queries(')
    wheel_queries=wheel_queries.replace('0x1f800000', 'reference_wheel_query_storage')
    write_changed(ROOT/'pc/generated/native/reference_wheel_surface_queries.c',wheel_queries)
    lod=(ROOT/'src/GTOS/select_lod.c').read_text()
    lod=re.sub(r' __asm__\("\$\d+"\)', '', lod)
    blocks=list(re.finditer(r'__asm__ volatile\s*\([\s\S]*?\);',lod))
    if len(blocks)!=3 or '.word 0x4aa00428' not in blocks[1].group():raise ValueError('Changed select_lod instruction blocks')
    replacements=['inv = 0x01000000 / fov_scale;', 'x=(short)x; y=(short)y; z=(short)z; x*=x; y*=y; z*=z;', '']
    for block,replacement in reversed(list(zip(blocks,replacements))):lod=lod[:block.start()]+replacement+lod[block.end():]
    lod=lod.replace('__asm__("" : "=r"(sum) : "0"(sum));','').replace('int select_lod(', 'int reference_select_lod(')
    if '__asm__' in lod:raise ValueError('Unported select_lod reference assembly')
    write_changed(ROOT/'pc/generated/native/reference_select_lod.c',lod)
    tint=(ROOT/'src/GTMAIN/car_palette_tint.c').read_text()
    barrier='__asm__ ("" : "=r"(texel) : "0"(texel), "r"(&s[x]));'
    if tint.count(barrier)!=1:raise ValueError('Changed car tint compiler barrier')
    write_changed(ROOT/'pc/generated/native/gtmain_car_palette_tint.c',tint.replace(barrier,''))
    prepare()
    # Keep part-command data sourced from the original game. The C++ loader
    # interprets it with bounds checks; the original C is a test oracle.
    out = ROOT/'pc/generated/native'
    source=(ROOT/'src/BOOT/pad_bindings.c').read_text().split('asm(')[0]
    source=source.replace('#include "pad_bindings.h"','#include "../../../src/BOOT/pad_bindings.h"').replace('init_pad_bindings(', 'native_init_controller_profile(')
    write_changed(out/'native_controller_defaults.c',source)
    source=(ROOT/'src/GTOS/pad_bind_actions.c').read_text()
    source=source.replace('#include <sys/types.h>','typedef unsigned char u_char;').replace('    printf("push %d::%d\\n", row, btn);','')
    write_changed(out/'native_pad_bind_actions.c',source)
    draw_units=['negcon_calib_draw','negcon_draw_steer_gauge','negcon_draw_pedal_gauge','negcon_draw_steer_capture_gauge','gauge_draw_band','gauge_draw_labeled_value','gauge_scale_x','draw_numeric_text','numeric_text_width','format_signed_byte']
    draw_globals=['g_gtos_us_ctrl_steering_label','g_gtos_us_ctrl_gauge_sublabels','g_gtos_us_ctrl_accel_label','g_gtos_us_ctrl_brakes_label','g_gtos_us_ctrl_exit_label','g_gtos_us_ctrl_push_r_hint','k_gtos_jp_ctrl_steer_max_prompt','k_gtos_jp_ctrl_steer_opp_max_prompt']
    for unit in draw_units:
        source=(ROOT/f'src/GTOS/{unit}.c').read_text().replace('__attribute__((aligned(4)))','').replace('__inline__','__inline')
        for name in draw_globals:source=source.replace('extern char '+name+'[];','extern char *'+name+';')
        source=re.sub(r'\b(g_gtos_\w+|k_gtos_\w+|negcon_\w+|gauge_\w+|draw_numeric_text|numeric_text_width|format_signed_byte|font_string_width_gtos|car_preview_draw|clamp_int|add_line_f2)\b',r'native_calib_\1',source)
        if '__asm__' in source:raise ValueError('Unadapted calibration drawing assembly')
        write_changed(out/f'calibration_{unit}.c',source)
    for unit in ['negcon_calib_enter','negcon_calib_update','negcon_calib_move_cursor','negcon_clamp_steer_range','step_clamped_value','clamp_int','min_int','max_int']:
        source=(ROOT/f'src/GTOS/{unit}.c').read_text()
        source=re.sub(r'__asm__\("\$\d+"\)','',source)
        source=re.sub(r'__asm__\("" : "=r"\((\w+)\) : "0"\(\1\)\);','',source)
        source=source.replace('__asm__("and %0, %1, %2" : "=r"(b1) : "r"(b0), "0"(b1));','b1 = b0 & b1;')
        if '__asm__' in source:raise ValueError('Unadapted neGcon calibration assembly')
        if unit=='negcon_calib_update':
            # The original eagerly reads an unused steering value even when
            # steering is digital (binding 7 would read before the raw packet).
            # Capture mode requires an analog binding; use zero otherwise.
            source=source.replace('val = *(buf + axis - 12);','val = axis >= 16 ? *(buf + axis - 12) : 0;')
        source=re.sub(r'\b(g_gtos_\w+|negcon_calib_\w+|negcon_clamp_steer_range|step_clamped_value|clamp_int|min_int|max_int|menu_play_sfx)\b',r'native_calib_\1',source)
        write_changed(out/f'calibration_{unit}.c',source)
    inventory=(ROOT/'src/GTMENU/car_part_slot_ptr.c').read_text()
    words=[int(v.strip(),0) for v in re.search(r'bit_tables\[28\] = \{(.*?)\};',inventory,re.S).group(1).split(',') if v.strip()]
    raw=struct.pack('<28I',*words)
    counts=struct.unpack_from('<21H',raw,24);offsets=struct.unpack_from('<21H',raw,68)
    write_changed(out/'simulation_part_inventory.hpp','constexpr unsigned inventory_counts[]={'+','.join(map(str,counts))+'};\nconstexpr unsigned inventory_offsets[]={'+','.join(map(str,offsets))+'};\n')
    inventory=re.sub(r'asm\(.*?\);','',inventory,flags=re.S).replace('extern unsigned short k_gtmenu_part_owned_off_biased[];','#define k_gtmenu_part_owned_off_biased ((unsigned short *)k_gtmenu_part_owned_bit_tables+19)')
    write_changed(out/'reference_part_inventory.c',inventory)
    logos=(ROOT/'src/GTMENU/load_car_logo_us.c').read_text()
    logo_code=['struct SimulationLogoEntry {const char* prefix;int icon,offset;};']
    for source_name,target in [('k_gtmenu_us_logo_entries','simulation_logos'),('k_gtmenu_us_alt_logo_entries','simulation_alt_logos')]:
        body=re.search(source_name+r'\[\] = \{(.*?)\};',logos,re.S).group(1)
        rows=re.findall(r'\{ "([^"]+)", (-?\d+), (-?\d+) \}',body)
        logo_code.append('constexpr SimulationLogoEntry '+target+'[]={'+','.join('{"'+name+'",'+icon+','+offset+'}' for name,icon,offset in rows)+'};')
    icons=(ROOT/'src/GTMENU/menu_icons.c').read_text()
    columns=[]
    for name in ['g_gtmenu_sys_icon_clut_coords','g_gtmenu_sys_icon_tex_coords','k_gtmenu_sys_icon_sizes']:
        body=re.search(name+r'\[26\] = \{(.*?)\};',icons,re.S).group(1)
        columns.append(re.findall(r'\{ (\d+), (\d+) \}',body))
    if any(len(col)!=26 for col in columns):raise ValueError('Invalid US icon table')
    logo_code.append('constexpr unsigned simulation_icon_coords[26][6]={'+','.join('{'+','.join(v for col in columns for v in col[i])+'}' for i in range(26))+'};')
    write_changed(out/'simulation_logo_tables.hpp','\n'.join(logo_code)+'\n')
    special=(ROOT/'src/GTMENU/is_special_race_car.c').read_text().split('#if defined(VERSION_US)')[0]
    special=re.sub(r'__asm__\("\$\d+"\)','',special)
    special=re.sub(r'__asm__\(.*?\);','',special,flags=re.S).replace('static const char','const char')
    write_changed(out/'reference_special_car.c',special)
    commands=(ROOT/'src/GTMAIN/apply_part_commands.c').read_text()
    build=(ROOT/'src/GTMAIN/build_car_spec_from_parts.c').read_text()
    constants=commands.split('void crt_memcpy')[0].replace('#include "part_table.h"','')
    constants+='\n'+build[build.index('static unsigned int k_gtmain_part_cmd_turbo_boost'):build.index('static struct PartEntry')]
    write_changed(out/'gtmain_part_commands.hpp',constants)
    commands=commands.replace('void crt_memcpy(void *, void *, int);','#include <string.h>').replace('crt_memcpy(', 'memcpy(')
    write_changed(out/'reference_part_commands.c',commands)
    build=build.replace('extern void * crt_memcpy();','#include <string.h>').replace('crt_memcpy(', 'memcpy(')
    build=re.sub(r'__asm__\("\$\d+"\)','',build)
    build=build.replace('int copy_car_base_spec(int, int);','').replace('copy_car_base_spec((int)dst, (int)data);','memcpy(dst,data,386);')
    write_changed(out/'reference_build_car_spec.c',build)
    for unit in ['engine_torque_curve','engine_init_turbo_curve']:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        if unit=='engine_torque_curve':source=source.split('/* struct DynoCurve')[0]
        source=re.sub(r'__asm__\("\$\d+"\)','',source)
        source=re.sub(r'__asm__\(""[^;]*\);','',source)
        if '__asm__' in source:raise ValueError(f'Unported engine initializer {unit}')
        write_changed(out/f'gtmain_{unit}.c',source)
    physics=(ROOT/'src/GTMAIN/physics_tables.c').read_text()
    curve=physics[physics.index('typedef struct {'):physics.index('struct DragCurve {')]
    curve=curve.replace(' << 12',' * 4096')
    write_changed(out/'gtmain_curve_eval_i32.c','#include "gt_phys_math.h"\n'+curve)
    source=(ROOT/'src/GTMAIN/car_physics_init.c').read_text()
    source=source[source.index('#include "car_physics.h"'):]
    source=re.sub(r'^#define FMUL_I.*$', '#define FMUL_I(a,b) FMUL(a,b)',source,flags=re.M)
    source=re.sub(r'asm\(.*?\);','',source,flags=re.S)
    source=source.replace(' << 12',' * 4096')
    source+='\n_Static_assert(sizeof(CarParam)==sizeof(CarCfg)+8,"CarParam layout");\n'
    source=source.replace('static unsigned char g_gtmain_rear_tire_grip_mult','unsigned char g_gtmain_rear_tire_grip_mult')
    write_changed(out/'gtmain_car_physics_init.c',source)
    source=(ROOT/'src/GTMAIN/car_find_peak_slip_angle.c').read_text()
    source=source.replace('extern short gt_sin_tbl[];','extern const short *gt_sin_tbl;').replace('extern short gt_cos_tbl[];','extern const short *gt_cos_tbl;').replace(' << 12',' * 4096')
    write_changed(out/'gtmain_car_find_peak_slip_angle.c',source)
    source=(ROOT/'src/GTOS/fixed_sqrt.c').read_text()
    source=re.sub(r'__asm__ volatile \(.*?\);','leading = native_count_leading_zeros(value);',source,flags=re.S)
    write_changed(out/'gtmain_fixed_sqrt.c','int native_count_leading_zeros(unsigned int);\n'+source)
    write_changed(out/'simulation_cursor_sqrt.c',('int native_count_leading_zeros(unsigned int);\n'+source).replace('fixed_sqrt','simulation_cursor_sqrt').replace('native_count_leading_zeros','simulation_cursor_clz'))
    for unit in ['cursor_navigate','cursor_move','cursor_snap','cursor_glide','cursor_hit_rects','cursor_snap_nearest']:
        cursor=(ROOT/f'src/GTMENU/{unit}.c').read_text()
        cursor=re.sub(r'__asm__(?: volatile)?\(.*?\);','',cursor,flags=re.S)
        cursor=re.sub(r'\bg_gtmenu_', 'simulation_',cursor)
        cursor=re.sub(r'\bcursor_', 'simulation_cursor_',cursor)
        cursor=cursor.replace('fixed_sqrt','simulation_cursor_sqrt')
        cursor=cursor.replace('(dx << 12)', '(dx * 4096)').replace('(dy << 12)', '(dy * 4096)')
        write_changed(out/f'simulation_{unit}.c',cursor)
    widget_source=(ROOT/'src/GTMENU/page_widgets.c').read_text().split('typedef struct PageWidgetNode')[0]
    scroll=(ROOT/'src/GTMENU/scroll_list_event.c').read_text().split('void scroll_list_activate_gtmenu(int input_mode)')[0]
    scroll=scroll.replace('#include "page_draw.h"','void simulation_list_draw_menu_page(int);')
    scroll=scroll.replace('__attribute__((aligned(4)))','')
    for symbol in ['g_gtmenu_','scroll_list_','car_list_select_item','menu_play_sfx_gtmenu','load_menu_page','on_menu_page_enter','get_back_page','draw_menu_page']:
        scroll=re.sub(r'\b'+symbol, 'simulation_list_'+symbol,scroll)
    scroll=scroll.replace('simulation_list_simulation_list_draw_menu_page','simulation_list_draw_menu_page')
    write_changed(out/'simulation_scroll_event.c',scroll)
    widget_source=widget_source.replace('#include "menu_overlays.h"','')
    for filename,source in [('simulation_widget_type.c',widget_source),('simulation_widget_flags.c',(ROOT/'src/GTMENU/page_widget_flags.c').read_text())]:
        source=re.sub(r'\bg_gtmenu_', 'simulation_',source)
        source=re.sub(r'\bg_menu_key_', 'simulation_menu_key_',source)
        source=source.replace('gtmenu_strcasecmp','simulation_strcasecmp')
        source=source.replace('page_widget_type_from_name','simulation_widget_type_from_name')
        source=source.replace('page_set_carspec2_hidden','simulation_set_carspec2_hidden').replace('page_set_hifi_locked','simulation_set_hifi_locked')
        write_changed(out/filename,source)
    setup=re.search(r'static unsigned char drag_setup\[48\] = \{(.*?)\};',physics,re.S).group(1)
    setup=[int(v.strip(),0) for v in setup.split(',') if v.strip()]
    constants='#include "car_physics.h"\n'
    constants+=f'int g_gtmain_air_density_q12={setup[0]*4096//10};\n'
    constants+='unsigned char g_gtmain_front_tire_grip_mult[4]={100,100,100,100};\n'
    constants+='static int rolling_xs[8]={'+','.join(str(v*2276) for v in setup[3:11])+'};\n'
    constants+='static int rolling_ys[8]={'+','.join(str(v*4096//1000) for v in setup[11:19])+'};\n'
    constants+='EngineCurve g_gtmain_aero_drag_curve={8,0,0,rolling_xs,rolling_ys};\n'
    constants+='int g_gtmain_surface_drag_scale_q12[8]={'+','.join(str(v*4096//10) for v in setup[35:43])+'};\n'
    write_changed(out/'gtmain_aero_constants.c',constants)
    for unit in ['car_apply_player_input','car_update_player_controls']:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        source='#include "car_physics.h"\nextern PhysScratch native_drivetrain_scratch;\n'+source
        source=source.replace('*(volatile int *)0x1f800000','native_drivetrain_scratch.step_time')
        source=source.replace('(int *)0x1f8001fc + a2','(int *)native_drivetrain_scratch.ctrl + a2')
        if '0x1f800' in source:raise ValueError(f'Unported player controls {unit}')
        write_changed(out/f'gtmain_{unit}.c',source)
    setup=(ROOT/'src/GTMAIN/gtmain_race_setup.c').read_text()
    setup=re.search(r'race_setup_defaults\[72\] = \{(.*?)\};',setup,re.S).group(1)
    setup=re.sub(r'/\*.*?\*/','',setup,flags=re.S)
    setup=[int(v.strip(),0) for v in setup.split(',') if v.strip()]
    controls='const unsigned char native_player_control_defaults[22]={'+','.join(map(str,setup[47:69]))+'};\n'
    controls+='unsigned char g_gtmain_ai_assist_cfg_table[22]={'+','.join(map(str,setup[48:70]))+'};\n'
    for name in ['steer_spring_gain','steer_damper_gain','steer_return_gain','tcs_base_scale','tcs_slip_gain','abs_front_base_scale','abs_rear_base_scale']:
        controls+=re.search(r'int g_gtmain_'+name+r'_q12 = [^;]+;',physics).group(0)+'\n'
    write_changed(out/'gtmain_player_control_defaults.c',controls)
    for unit in ['step_car_dynamics','car_apply_collision_force','car_update_tire_wear','car_cache_step_deltas']:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        source='#include "car_physics.h"\n#include "gt_phys_math.h"\nextern PhysScratch native_drivetrain_scratch;\nextern int native_step_deltas[6][4];\n'+source
        source=source.replace('extern short gt_sin_tbl[];','extern const short *gt_sin_tbl;').replace('extern short gt_cos_tbl[];','extern const short *gt_cos_tbl;')
        source=source.replace('#define SPAD ((CarDynamicsScratchpad *)0x1f800000)','#define SPAD ((CarDynamicsScratchpad *)&native_drivetrain_scratch)')
        source=source.replace('*(volatile int *)0x1f800000','native_drivetrain_scratch.step_time')
        source=source.replace('((SpadRoot5D *)0x1f800000)->dt','native_drivetrain_scratch.step_time')
        source=source.replace('PHYS_SCRATCH->','native_drivetrain_scratch.').replace('SCRATCH_STEP_TIME','native_drivetrain_scratch.step_time')
        source=source.replace('((int (*)[4])0x1f8000b4)[i]','native_step_deltas[i]')
        source=re.sub(r'__asm__\("\$\d+"\)','',source)
        source=re.sub(r'sum_load \+= \(\{.*?\}\);','sum_load += FMUL(sub->wheel[k].load,g_gtmain_surface_drag_scale_q12[sub->wheel[k].surface]);',source,flags=re.S)
        source=re.sub(r'SPAD->cars\[i\].drag = \(\{.*?\}\);','SPAD->cars[i].drag = FMUL(drag_c,sum_load);',source,flags=re.S)
        source=source.replace(' << 12',' * 4096')
        if '({' in source or '__asm__' in source or '0x1f800' in source:raise ValueError(f'Unported dynamics source {unit}')
        write_changed(out/f'gtmain_{unit}.c',source)
    for unit in ['car_collisions','car_scale_step_delta']:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        if unit=='car_collisions':
            source=source.split('extern int frame_rate;')[0]
            source=source.replace('static void car_update_wall_collision','void native_update_wall_collision')
            source=re.sub(r'#define SCRATCH_STEP_DELTA .*\n','',source)
            source=re.sub(r'__asm__[^;]*;','',source)
            source=source.replace('g_gtmain_us_countdown_secs','native_wall_countdown')
        source='#include "car_physics.h"\nextern PhysScratch native_drivetrain_scratch;\n'+source
        source=source.replace('SCRATCH_STEP_TIME','native_drivetrain_scratch.step_time').replace(' << 12',' * 4096')
        if '__asm__' in source or '0x1f800' in source:raise ValueError(f'Unported wall source {unit}')
        write_changed(out/f'gtmain_{unit}.c',source)
    for unit in ['car_place','course_surface_probe','car_update_corners','car_reset']:
        source=(ROOT/f'src/GTMAIN/{unit}.c').read_text()
        source=source.replace('extern short gt_sin_tbl[];','extern const short *gt_sin_tbl;').replace('extern short gt_cos_tbl[];','extern const short *gt_cos_tbl;')
        source=source.replace('query_course_surface(', 'native_placement_surface(').replace('course_distance(', 'native_placement_distance(')
        if unit=='car_place':
            source=source.replace('void oval_track_frame_set(void *, void *, void *);','')
            source=source.replace('    if (car->state == 4) {\n        oval_track_frame_set(car->pos, car->axis_x, car->axis_y);\n    }','')
        if unit=='car_reset':
            source=source.replace('extern int g_gtmain_ai_rubberband_mode;','extern unsigned char g_gtmain_boost_and_tire_tune_bytes[];')
            source=source.replace('&g_gtmain_ai_rubberband_mode','(g_gtmain_boost_and_tire_tune_bytes+2)')
        source=source.replace(' << 4',' * 16').replace(' << 12',' * 4096')
        write_changed(out/f'gtmain_{unit}.c',source)
    import prepare_memory_card
    prepare_memory_card.generate(ROOT,out,write_changed)
    prepare_memory_card.generate_simulation(ROOT,out,write_changed)
