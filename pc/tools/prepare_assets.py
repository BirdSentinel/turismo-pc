"""Extract authenticated embedded assets; never execute the PS1 programs.

PSLZ decoding follows docs/formats.md. Output stays separate from data/.
Only the US release is currently supported by the native development target.
"""
import argparse
import csv
import hashlib
import io
import json
import pathlib
import re
import struct

ROOT = pathlib.Path(__file__).resolve().parents[2]


def u32(data, offset):
    return struct.unpack_from('<I', data, offset)[0]


def unpack_pslz(packed):
    if len(packed) < 2048 or packed[:8] != b'PS-X EXE':
        raise ValueError('Not a PS-X executable')
    pc, base, size = u32(packed, 0x10), u32(packed, 0x18), u32(packed, 0x1c)
    desc = 2048 + pc - base - 28
    if not 2048 <= desc <= len(packed) - 28 or packed[desc:desc+4] != b'PSLZ':
        raise ValueError('Missing PSLZ descriptor')
    _, last, out_size, src_last, reloc, copy_size, entry = struct.unpack_from('<7I', packed, desc)
    if not 0 < out_size <= 2 * 1024 * 1024 or last - base + 1 != out_size:
        raise ValueError('Invalid PSLZ output bounds')
    if size > len(packed) - 2048 or size > out_size:
        raise ValueError('Invalid PSLZ input bounds')
    mem = bytearray(out_size)
    mem[:size] = packed[2048:2048+size]
    src, dst = src_last - base, last - base

    def take():
        nonlocal src
        if not 0 <= src < len(mem):
            raise ValueError('Truncated PSLZ stream')
        result = mem[src]
        src -= 1
        return result

    while src < dst:
        flags = take()
        for bit in range(8):
            if src >= dst:
                break
            if flags & (1 << bit):
                length, code = take() + 3, take()
                distance = (((code & 127) << 8) | take()) + 1 if code & 128 else code + 1
                if dst - length + 1 < 0 or dst + distance >= len(mem):
                    raise ValueError('Invalid PSLZ back-reference')
                for _ in range(length):
                    mem[dst] = mem[dst + distance]
                    dst -= 1
            else:
                value = take()
                mem[dst] = value
                dst -= 1
    header = bytearray(packed[:2048])
    struct.pack_into('<I', header, 0x10, entry)
    struct.pack_into('<I', header, 0x1c, out_size)
    struct.pack_into('<II', header, 0x20, 0, 0)
    return bytes(header + mem), base


def table(path):
    lines = (line for line in path.read_text().splitlines() if not line.startswith('#'))
    return list(csv.DictReader(io.StringIO('\n'.join(lines)), delimiter='\t'))


def prepare(data_dir, output):
    output.mkdir(parents=True, exist_ok=True)
    builds = {row['program']: row for row in table(ROOT / 'config/gt/builds.tsv')}
    images = {}
    report = {'region': 'usa', 'executables': [], 'assets': []}
    for program, filename in [('BOOT_US', 'SCUS_941.94'), ('GTOS_US', 'GTOS.EXE'),
                              ('GTMENU_US', 'GTMENU.EXE'), ('GTMAIN_US', 'GTMAIN.EXE'), ('GTEND_US', 'GTEND.EXE')]:
        packed = (data_dir / filename).read_bytes()
        unpacked, base = unpack_pslz(packed)
        digest = hashlib.sha256(unpacked).hexdigest()
        expected = builds[program]['sha256']
        if digest != expected:
            raise ValueError(f'{filename}: unpacked SHA-256 {digest}, expected {expected}')
        images[program] = (unpacked, base)
        report['executables'].append({'program': program, 'file': filename, 'unpacked_sha256': digest,
                                      'packed_sha256': hashlib.sha256(packed).hexdigest(), 'bytes': len(unpacked)})
    extracted = set()
    main_image, _ = images['GTMAIN_US']
    wheel_source=(ROOT/'src/GTMAIN/wheel_icon_tim.c').read_text().split('};',1)[0].split('{',1)[1]
    wheel_icon=bytes(int(value,16) for value in re.findall(r'0x[0-9a-fA-F]+',wheel_source))
    wheel_at=main_image.find(wheel_icon)
    if len(wheel_icon)!=132 or wheel_at<0 or main_image.find(wheel_icon,wheel_at+1)!=-1:
        raise ValueError('Original wheel icon does not uniquely match authenticated GTMAIN_US')
    (output/'gtmain_wheel_icon.bin').write_bytes(main_image[wheel_at:wheel_at+len(wheel_icon)])
    report['assets'].append({'file':'gtmain_wheel_icon.bin','size':len(wheel_icon),'sha256':hashlib.sha256(wheel_icon).hexdigest(),'source':'Authenticated GTMAIN_US, matching wheel_icon_tim.c compressed TIM'})
    badge_hash='d02bbaaedef6b6f22b409b2ec6fb7256ccc5c6e26d17031490cadac536635033'
    badge_offsets=[at for at in range(len(main_image)-287) if main_image[at:at+4]==b'\x10\0\0\0' and hashlib.sha256(main_image[at:at+288]).hexdigest()==badge_hash]
    if len(badge_offsets)!=1:raise ValueError('Ambiguous original license medal icon TIM')
    (output/'gtmain_license_tier_icon_tim.bin').write_bytes(main_image[badge_offsets[0]:badge_offsets[0]+288])
    report['assets'].append({'file':'gtmain_license_tier_icon_tim.bin','size':288,'sha256':badge_hash,'source':'Authenticated GTMAIN_US, matched original medal-icon asset hash'})
    scene_prefix = struct.pack('<7I', 12, 12, 20, 24, 24, 24, 32)
    scene_at = main_image.find(scene_prefix)
    if scene_at < 0 or main_image.find(scene_prefix, scene_at + 1) != -1:
        raise ValueError('Ambiguous GTMAIN scene primitive stride table')
    scene_strides = main_image[scene_at:scene_at + 32]
    if struct.unpack('<8I', scene_strides) != (12, 12, 20, 24, 24, 24, 32, 36):
        raise ValueError('Unexpected GTMAIN scene primitive stride table')
    (output / 'gtmain_scene_strides.bin').write_bytes(scene_strides)
    report['assets'].append({'file': 'gtmain_scene_strides.bin', 'size': 32,
                            'sha256': hashlib.sha256(scene_strides).hexdigest(),
                            'source': 'Authenticated GTMAIN_US; complete eight-entry scene primitive stride table'})
    # The game's VLC table is addressed relative to video_mode_presets + 4.
    # Recover it from the fully hash-verified US GTOS image, not guessed host
    # linker adjacency. Only leading-zero groups 1..11 contain VLC entries.
    gtos, _ = images['GTOS_US']
    video_row = struct.pack('<10H', 0, 256, 240, 256, 0, 240, 512, 16, 255, 0)
    preset = gtos.find(video_row)
    if preset < 0 or gtos.find(video_row, preset + 1) != -1:
        raise ValueError('US GTOS video table identity is ambiguous')
    vlc = bytes(256) + gtos[preset + 4 + 256:preset + 4 + 12 * 256]
    if len(vlc) != 3072 or u32(vlc, 256) != 0x14000002:
        raise ValueError('US GTOS VLC table identity mismatch')
    (output / 'gtos_mdec_vlc.bin').write_bytes(vlc)
    report['assets'].append({'file': 'gtos_mdec_vlc.bin', 'size': len(vlc),
                            'sha256': hashlib.sha256(vlc).hexdigest(),
                            'source': 'Authenticated GTOS_US; video mode table + 4, VLC groups 1..11; unused group 0 zeroed'})
    for row in table(ROOT / 'config/gt/assets.tsv'):
        if row['program'] not in images:
            continue
        image, base = images[row['program']]
        offset, size = int(row['address'], 0) - base + 2048, int(row['size'], 0)
        if offset < 2048 or offset + size > len(image):
            raise ValueError(f"Asset bounds: {row['symbol']}")
        blob = image[offset:offset+size]
        digest = hashlib.sha256(blob).hexdigest()
        if digest != row['sha256']:
            raise ValueError(f"Asset hash mismatch: {row['symbol']}")
        name = pathlib.Path(row['include']).stem + '.bin'
        if name not in extracted:
            (output / name).write_bytes(blob)
            extracted.add(name)
            report['assets'].append({'file': name, 'size': size, 'sha256': digest})
    (output / 'assets-report.json').write_text(json.dumps(report, indent=2) + '\n')
    print(f"Verified {len(images)} US executables; extracted {len(report['assets'])} authenticated assets.")


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--data', type=pathlib.Path, default=ROOT / 'data')
    parser.add_argument('--output', type=pathlib.Path, default=ROOT / 'pc/generated/assets')
    args = parser.parse_args()
    prepare(args.data, args.output)
