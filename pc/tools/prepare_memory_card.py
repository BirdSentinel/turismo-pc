"""Generate the original GTOS memory-card screen units for the native build.

The PS1 code addresses one contiguous run of BSS: the two GPU packet pools,
the memory-card save area and the operation record (gtos_bss_hi.c). The
native build supplies that run as native_mc_region and maps every alias onto
it, so pointer arithmetic between the aliases keeps working unchanged. The
localized strings live in native_mc_loc, filled from ARCADE.DAT exactly as the
original fills g_gtos_loc_strings_buf. Low-level card IO (mc_select_slot,
mc_io_poll and the BIOS file calls) is supplied by memory_card_gtos.cpp.
"""
import ast
import re

# Units compiled as-is apart from the mechanical edits in adapt().
UNITS = [
    'mc_screen', 'mc_screen_state_west', 'mc_setup_west', 'mc_prompt_input_us', 'prompt_answer',
    'mc_dialog_draw_line', 'mc_dialog_draw_two_lines_us', 'mc_dialog_set_font', 'mc_enable_cancel',
    'mc_disable_cancel', 'mc_init_save_header', 'mc_clear_save_buffer', 'mc_call_draw_callback',
    'game_data_pack', 'game_data_unpack', 'jis_to_sjis', 'gtos_mc_icons', 'draw_gradient_rect',
    'mc_read_dir_frames', 'mc_resolve_sector', 'mc_find_dir_entry', 'arcade_mc_bg_draw', 'lz77_decompress',
]
REGION = {
    'g_gtos_gpu_pkt_pool0': '(native_mc_region)',
    'g_gtos_gpu_pkt_pool1': '(native_mc_region + 0x10000)',
    'g_gtos_mc_save_area': '(native_mc_region + 0x20000)',
    'g_gtos_eu_mc_save_area': '(native_mc_region + 0x20000)',
    'g_gtos_mc_op_ctx': '(native_mc_region + 0x3f000)',
    'gtos_mc_op_state': '(*(struct MemoryCardState *)(native_mc_region + 0x3f000))',
    'g_gtmain_mc_file_category': '(native_mc_region[0x3f000 + 8])',
    'g_gtmain_mc_load_mode_flag': '(native_mc_region[0x3f000 + 9])',
    'g_gtmain_mc_replay_submode': '(*(int *)(native_mc_region + 0x3f000 + 88))',
    'g_gtos_us_mc_op_allow_cancel': '(native_mc_region[0x3f000 + 0x65])',
    'g_gtos_mc_screen_title_ptr': '(*(char **)(g_gtos_mc_screen_desc + 4))',
    'g_gtos_mc_screen_flags_hi': '(g_gtos_mc_screen_desc[1])',
    'g_gtos_mc_screen_mode_id': '(g_gtos_mc_screen_desc[24])',
    'g_gtos_save_game_ram': 'native_mc_save_game_ram',
    'g_gtos_save_game_edc': '(*(int *)(native_mc_save_game_ram + 0x6ba4))',
    'g_gtmain_mc_dialog_choices_0': '((char *)g_gtos_mc_slot_choices_us)',
    'g_gtmain_mc_dialog_choices_1': '((char *)g_gtos_mc_slot_change_choices_us)',
    'g_gtmain_mc_dialog_choices_2': '((char *)g_gtos_mc_overwrite_choices_us)',
    'g_gtmain_mc_dialog_choices_3': '((char *)g_gtos_mc_confirm_yesno_choices_us)',
}
LOC_SIZE = 0x2360


def loc_labels(root):
    """Offsets of every US label inside g_gtos_loc_strings_buf."""
    bss = (root/'src/GTOS/gtos_bss_hi.c').read_text().split('#elif')[0]
    offset, labels = 0, {}
    for quoted in re.findall(r'"(?:[^"\\]|\\.)*"', bss):
        line = ast.literal_eval(quoted)
        for name in re.findall(r'\.globl\t(\w+)', line):
            if offset < 5350 or 0x19c0 <= offset < LOC_SIZE:  # the two ARCADE.DAT text blocks
                labels.setdefault(name, offset)
        match = re.search(r'\.space\s+(\d+)', line)
        if match:
            offset += int(match.group(1))
    if labels.get('g_gtos_loc_strings_buf') != 0 or labels.get('k_gtos_mc_title_save_replay_jp') != 10:
        raise ValueError('Changed GTOS localized string layout')
    return labels


KNOWN = {'VERSION_US': True, 'VERSION_EU': False, 'GTMAIN_EXTERNAL_MC_STRINGS': False, 'GTOS_MC_JOINED': False}


def resolve_version(source):
    """Keep the US branches of conditionals that only test version macros."""
    def evaluate(expr):
        if set(re.findall(r'\b[A-Z_][A-Z0-9_]*\b', expr)) - set(KNOWN) - {'defined'}:
            return None
        expr = re.sub(r'defined\s*\(?\s*(\w+)\s*\)?', lambda m: str(KNOWN[m.group(1)]), expr)
        return eval(expr.replace('||', ' or ').replace('&&', ' and ').replace('!', ' not '))
    out, stack = [], []  # (resolved, emitting, taken)
    for line in source.split('\n'):
        stripped = line.strip()
        directive = re.match(r'#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)', stripped)
        live = all(frame[1] for frame in stack if frame[0])
        if not directive:
            if live:
                out.append(line)
            continue
        kind, rest = directive.group(1), directive.group(2).strip()
        if kind in ('ifdef', 'ifndef', 'if'):
            expr = f'defined({rest})' if kind == 'ifdef' else f'!defined({rest})' if kind == 'ifndef' else rest
            value = evaluate(expr)
            stack.append((value is not None, bool(value), bool(value)))
            if value is None and live:
                out.append(line)
        elif kind == 'elif':
            resolved, _, taken = stack[-1]
            if not resolved:
                raise ValueError('Unresolved #elif in memory-card unit')
            value = evaluate(rest)
            stack[-1] = (True, not taken and bool(value), taken or bool(value))
        elif kind == 'else':
            resolved, _, taken = stack[-1]
            stack[-1] = (resolved, not taken, True)
            if not resolved and live:
                out.append(line)
        else:
            resolved = stack.pop()[0]
            if not resolved and all(frame[1] for frame in stack if frame[0]):
                out.append(line)
    return '\n'.join(out)


def adapt(unit, source, names):
    source = resolve_version(source)
    source = source.replace('__attribute__((aligned(4)))', '').replace('__inline__', '__inline')
    # Declarations of the mapped storage would expand to invalid C.
    for name in names:
        source = re.sub(r'^extern [^;(]*\b' + name + r'\b[^;]*;\n', '', source, flags=re.M)
    if unit == 'mc_screen_state_west':
        source = re.sub(r'void \*g_gtos_mc_screen_title_ptr\[5\] = \{[^}]*\};\nint g_gtos_mc_screen_mode_id = 5;\n', '', source)
        source = re.sub(r'asm\("\\t\.globl\\tg_gtmain_mc_dialog_choices_0.*?\);\n', '', source, flags=re.S)
    if unit == 'mc_setup_west':
        source = source.replace('asm("\\t.comm\\tgtos_mc_op_state, 1200\\n");\n', '')
    if unit == 'draw_gradient_rect':
        start = source.index('static void add_poly_g4(char *a0')
        end = source.index('static void add_poly_g4();')
        source = source[:start] + 'void *native_add_poly_g4(int ot, const short *xy, const void *rgb);\n' + \
            source[end + len('static void add_poly_g4();'):]
        source = source.replace('add_poly_g4(ot, xy, rgb);', 'native_add_poly_g4(ot, xy, rgb);')
        source = source.replace('extern unsigned int *g_gtos_gpu_pkt_ptr;\n', '')
    if unit == 'lz77_decompress':
        # Unaligned MIPS loads of the token bytes; little-endian, so the
        # low bytes are the next bytes of the stream.
        source = source.replace('__asm__ volatile("lwr %0, 0(%1)" : "=r"(w) : "r"(src));', 'w = src[0];')
        source = source.replace('__asm__ volatile("lwl %0, 2(%2)" : "=r"(w) : "0"(w), "r"(src));',
                                'w = src[-1] | (src[0] << 8) | ((unsigned int)src[1] << 16);')
        # The word copy is a speed-up of the byte loop that follows it.
        source = re.sub(r'\n                if \(dist >= 4\) \{.*?\n                \}\n', '\n', source, count=1, flags=re.S)
    if unit == 'gtos_mc_icons':
        # The decoder may look one byte past a back-reference token.
        source = re.sub(r'(lzss)\[(\d+)\]', lambda m: f'{m.group(1)}[{int(m.group(2)) + 4}]', source)
    if unit == 'mc_screen':
        source = source.replace('#include <stdio.h>', '#include <stdio.h>\n#define printf(...) ((void)0)')
    source = re.sub(r'\bcrt_sprintf_gtos_alias\b', 'native_mc_sprintf', source)
    source = re.sub(r'\bcrt_memset\b', 'native_mc_memset', source)
    source = re.sub(r'\bcrt_memcpy\b', 'native_mc_memcpy', source)
    if '__asm__' in source or re.search(r'\basm\s*\(', source) or '({' in source:
        raise ValueError(f'Unported assembly in memory-card unit {unit}')
    return source


def generate(root, out, write_changed):
    labels = loc_labels(root)
    names = dict(REGION)
    for name, offset in labels.items():
        if name not in names:
            names[name] = f'(native_mc_loc + {offset})'
    prelude = ['/* Generated by pc/tools/prepare_memory_card.py. */',
               '#include <string.h>', '#include <stdio.h>', '#include "memory_card_state.h"', '#include "choice.h"',
               'extern char native_mc_region[], native_mc_loc[], *native_mc_save_game_ram;',
               'extern char g_gtos_mc_screen_desc[];',
               'extern void *g_gtos_mc_slot_choices_us[4], *g_gtos_mc_slot_change_choices_us[4];',
               'extern void *g_gtos_mc_overwrite_choices_us[4], *g_gtos_mc_confirm_yesno_choices_us[4];']
    prelude += [f'#define {name} {value}' for name, value in names.items()]
    write_changed(out/'gtos_mc_native.h', '\n'.join(prelude) + '\n')
    for unit in UNITS:
        source = (root/f'src/GTOS/{unit}.c').read_text()
        source = adapt(unit, source, names)
        write_changed(out/f'gtos_mc_{unit}.c', '#include "gtos_mc_native.h"\n' + source)
    # The Western kanji helpers draw kerned ASCII while the overlay is live.
    menu_loop = (root/'src/GTOS/menu_loop.c').read_text()
    parts = []
    for begin, end in [('void draw_kanji_string_west(', 'asm("\\t.globl\\tdraw_kanji_string'),
                       ('int kanji_string_width_west(', 'asm("\\t.globl\\tkanji_string_width'),
                       ('void kanji_cache_enable(void)', 'static void kanji_cache_disable')]:
        start = menu_loop.index(begin)
        parts.append(menu_loop[start:menu_loop.index(end, start)])
    kanji = ('extern char g_gtos_menu_overlay_active;\nint draw_text_kerned();\nint font_text_width_spaced();\n'
             + ''.join(parts))
    write_changed(out/'gtos_mc_kanji_west.c', kanji)


# Simulation (GTMENU) save/load pages: the original page state machine and its
# box drawing; card requests and the game-record copies are native hooks.
SIM_UNITS = ['save_load_state_machine', 'save_load_draw_page_west', 'save_load_draw_choice', 'save_load_darken_choices',
             'save_load_darken_other', 'save_load_hide_other', 'save_load_draw_footer_us', 'save_load_open',
             'save_load_return_to_menu_us', 'save_load_draw', 'save_load_event', 'pulse_box', 'darken_box', 'draw_text_in_box']
SIM_HOOKS = ['pulse_box', 'darken_box', 'draw_text_in_box', 'jis_to_sjis', 'menu_font_select', 'menu_font_set_color',
             'menu_font_measure_text', 'menu_font_draw_text', 'load_menu_page', 'draw_menu_page', 'draw_filled_rect',
             'emit_tpage_prim', 'heap_alloc', 'heap_free', 'upload_kanji_vram', 'mc_request_init', 'mc_request_poll',
             'mc_request_queue_check', 'mc_request_read', 'mc_request_write', 'mc_request_finish', 'mc_request_clear_state',
             'mc_file_exists', 'mc_format_slot', 'menu_play_sfx_gtmenu', 'save_pack_buffer', 'save_checksum_ok',
             'apply_loaded_save_us', 'sound_apply_volume_options', 'game_day_get', 'save_state_reset', 'draw_kanji_text',
             'g_gtmenu_mc_last_result', 'g_gtmenu_active_event_handler', 'g_gtmenu_prev_page_id', 'g_gtmenu_cur_page_id',
             'g_gtmenu_unlock_flags', 'g_gtmenu_us_default_pulse_state', 'g_gtmenu_us_loc_mc_checking_str']
# gtmenu_bss_mid.c (US): the save/load block, relative to g_gtmenu_saveload_buf_ptr.
SIM_REGION = {'g_gtmenu_saveload_buf_ptr': 0, 'g_gtmenu_us_saveload_work_buf': 0, 'g_gtmenu_saveload_cursor': 10,
              'g_gtmenu_saveload_mode': 12, 'g_gtmenu_saveload_page': 14, 'g_gtmenu_saveload_slot': 16,
              'g_gtmenu_saveload_mc_req': 18, 'g_gtmenu_us_saveload_mc_req': 18, 'g_gtmenu_saveload_mc_status': 22,
              'g_gtmenu_saveload_opt_boxes': 28, 'g_gtmenu_saveload_opt_box1': 36, 'g_gtmenu_saveload_ok_sfx': 44,
              'g_gtmenu_saveload_cancel_sfx': 46, 'g_gtmenu_saveload_prev_handler': 48, 'g_gtmenu_us_saveload_prev_handler': 48}


def sim_region_layout(root):
    bss = (root/'src/GTMENU/gtmenu_bss_mid.c').read_text().split('#elif')[0]
    lines = [ast.literal_eval(q) for q in re.findall(r'"(?:[^"\\]|\\.)*"', bss)]
    start = next(i for i, line in enumerate(lines) if 'g_gtmenu_saveload_buf_ptr:' in line)
    offset, found = 0, {}
    for line in lines[start:]:
        for name in re.findall(r'\.globl\t(\w+)', line):
            found.setdefault(name, offset)
        match = re.search(r'\.space\s+(\d+)', line)
        if match:
            offset += int(match.group(1))
        if offset > 64:
            break
    expected = dict(SIM_REGION, g_gtmenu_saveload_state=8)
    for name, value in expected.items():
        if found.get(name) != value:
            raise ValueError(f'Changed GTMENU save/load layout at {name}')


def sim_adapt(root, unit, source):
    source = resolve_version(source)
    header = (root/'src/GTMENU/mc_request.h').read_text()
    source = source.replace('#include "mc_request.h"', header)
    for name in SIM_HOOKS:
        source = re.sub(r'\b' + name + r'\b', 'native_sl_' + name, source)
    source = re.sub(r'\bpslz_decompress\b', 'lz77_decompress', source)
    source = re.sub(r'\bcrt_memset\b', 'native_mc_memset', source)
    source = source.replace('__attribute__((aligned(4)))', '')
    source = re.sub(r'__asm__\("" : "=r"\(dx\), "=r"\(dy\) : "0"\(dx\), "1"\(dy\)\);', '', source)
    source = re.sub(r'asm\("\\t\.globl\\tg_gtmenu_saveload_pulse_state.*?\);\n', '', source, flags=re.S)
    source = source.replace('asm("\\t.rdata\\n\\t.align\\t2\\n\\t.word\\t0\\n\\t.text\\n");\n', '')
    # Storage aliases become typed views of native_sl_region.
    def view(match):
        type_, name, array = match.group(1).strip(), match.group(2), match.group(3)
        offset = SIM_REGION[name]
        if array:
            return f'#define {name} (({type_} *)(native_sl_region + {offset}))'
        return f'#define {name} (*({type_} *)(native_sl_region + {offset}))'
    names = '|'.join(SIM_REGION)
    source = re.sub(r'^extern ([\w ]+?\s*\**)\s*\b(' + names + r')\b(\[\])?;', view, source, flags=re.M)
    source = re.sub(r'^extern int g_gtmenu_saveload_pulse_state;',
                    'extern int g_gtmenu_west_mc_pulse_state;\n#define g_gtmenu_saveload_pulse_state g_gtmenu_west_mc_pulse_state', source, flags=re.M)
    source = re.sub(r'^extern char g_gtmenu_saveload_pulse_phase;',
                    '#define g_gtmenu_saveload_pulse_phase (((char *)&g_gtmenu_west_mc_pulse_state)[1])', source, flags=re.M)
    source = re.sub(r'^void native_mc_memset\(.*?\);\n', '', source, flags=re.M)
    if '__asm__' in source or re.search(r'\basm\s*\(', source) or '({' in source:
        raise ValueError(f'Unported assembly in save/load unit {unit}')
    return source


def generate_simulation(root, out, write_changed):
    sim_region_layout(root)
    prelude = ['/* Generated by pc/tools/prepare_memory_card.py. */', '#include <string.h>',
               '#include "save_load_state.h"', 'extern char native_sl_region[];',
               '#ifdef _MSC_VER', '#define __attribute__(x)', '#endif', 'int native_mc_memset();', 'void *lz77_decompress(unsigned char *, unsigned char *, int);',
               '#define g_gtmenu_saveload_state (*(SaveLoadState *)(native_sl_region + 8))']
    write_changed(out/'gtmenu_sl_native.h', '\n'.join(prelude) + '\n')
    for unit in SIM_UNITS:
        source = sim_adapt(root, unit, (root/f'src/GTMENU/{unit}.c').read_text())
        write_changed(out/f'gtmenu_sl_{unit}.c', '#include "gtmenu_sl_native.h"\n' + source)
    # The compressed save icon (gtmenu_save_icon.s) that the save builder
    # decompresses into the card header, as little-endian words.
    words = []
    for line in (root/'src/GTMENU/gtmenu_save_icon.s').read_text().splitlines():
        if line.strip().startswith('dw'):
            words += [int(word.strip().lstrip('$'), 16) for word in line.strip()[2:].split(',')]
    if not words:
        raise ValueError('GTMENU save icon has no data')
    data = b''.join(word.to_bytes(4, 'little') for word in words)
    rows = [', '.join(f'0x{byte:02x}' for byte in data[i:i + 16]) for i in range(0, len(data), 16)]
    write_changed(out/'gtmenu_sl_save_icon.c', '/* Generated from src/GTMENU/gtmenu_save_icon.s by pc/tools/prepare_memory_card.py. */\n'
                  f'char k_gtmenu_mc_save_icon_data[{len(data) + 4}] = {{\n    ' + ',\n    '.join(rows) + '\n};\n')
