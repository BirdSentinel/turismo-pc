"""Relocate authenticated ending strings and adapt original credits C to the host."""
import hashlib
import re
import struct
from prepare_assets import ROOT, table, unpack_pslz


def prepare_credits(out, write_changed):
    image, base = unpack_pslz((ROOT / 'data/GTEND.EXE').read_bytes())
    build = next(r for r in table(ROOT / 'config/gt/builds.tsv') if r['program'] == 'GTEND_US')
    if hashlib.sha256(image).hexdigest() != build['sha256']:
        raise ValueError('Unauthenticated credits executable')
    asm = (ROOT / 'src/GTEND/gtend_data_2.s').read_text()
    strings = {}
    code = ['typedef struct { int type; char *str; } CreditSrc;']
    for label, body in re.findall(r'(\.Lstr_[0-9a-f]+):\s*\n(.*?)(?=\n[^\s]|\n\s*section)', asm, re.S):
        raw = b''.join(struct.pack('<I', int(v, 16)) for v in re.findall(r'\$([0-9a-f]+)', body))
        address = int(label.split('_')[1], 16)
        offset = 2048 + address - base
        if not raw or image[offset:offset+len(raw)] != raw or b'\0' not in raw:
            raise ValueError('Credits string differs from authenticated executable: ' + label)
        name = 'native_credit_' + label.split('_')[1]
        strings[label] = name
        code.append('static char ' + name + '[]={' + ','.join(map(str, raw.split(b'\0')[0]+b'\0')) + '};')
    entries = re.findall(r'dw\s+\$([0-9a-f]+),\s*(\.Lstr_[0-9a-f]+)', asm.split('k_gtend_credits_source_table:')[1])
    raw_table = b''.join(struct.pack('<II', int(t, 16), int(s.split('_')[1], 16)) for t, s in entries)
    if len(entries) != 296 or image.count(raw_table) != 1:
        raise ValueError('Credits table differs from authenticated executable')
    code.append('CreditSrc native_ending_k_gtend_credits_source_table[]={')
    code.extend('{' + str(int(t, 16)) + ',' + strings[s] + '},' for t, s in entries)
    code.append('};')
    write_changed(out / 'ending_credits_data.c', '\n'.join(code)+'\n')
    for unit in ['credits_layout_build', 'credits_reset', 'credits_remaining_scroll', 'credits_roll', 'credits_draw_text']:
        source = (ROOT / f'src/GTEND/{unit}.c').read_text()
        source = source.replace('__attribute__((aligned(4)))', '')
        source = re.sub(r'__asm__ volatile\("" : "=r"\((\w+)\) : "0"\(\1\)\);', '', source)
        source = source.replace('__asm__("$4")', '')
        if '__asm__' in source:
            raise ValueError('Unadapted credits assembly')
        source = re.sub(r'\b(credits_\w+|g_gtend_\w+|k_gtend_\w+|credit_items|font_measure_string_gtend|font_select|font_set_color|font_draw_string|add_flat_rect)\b', r'native_ending_\1', source)
        write_changed(out / f'ending_{unit}.c', source)
