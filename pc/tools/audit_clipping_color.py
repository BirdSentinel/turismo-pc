"""Verify color-operation ordering in the user's authenticated US images.

This inspects instruction bytes; it does not execute PS1 instructions.
RTPS updates the depth cue and DPCS consumes it (Sony Fall 1996 GTE
seminar, pages 54 and 63):
https://psx.arthus.net/sdk/Psy-Q/DOCS/TRAINING/FALL96/gte.pdf
"""
import argparse
import hashlib
import json
import struct
from pathlib import Path

from prepare_assets import ROOT, table, unpack_pslz


def audit(data):
    builds = {row['program']: row for row in table(ROOT / 'config/gt/builds.tsv')}
    result = []
    signature = struct.pack('<4I', 0x48034800, 0x48055000, 0x48025800, 0x48844000)
    depth_setup = struct.pack('<3I', 0x24190001, 0x48d9d800, 0x48c0e000)
    for program, filename in [('GTOS_US', 'GTOS.EXE'), ('GTMAIN_US', 'GTMAIN.EXE')]:
        image, base = unpack_pslz((data / filename).read_bytes())
        digest = hashlib.sha256(image).hexdigest()
        if digest != builds[program]['sha256']:
            raise ValueError(f'{filename}: unexpected original executable hash')
        offsets = [i for i in range(2048, len(image) - 360, 4) if image[i:i+16] == signature]
        if len(offsets) != 2:
            raise ValueError(f'{filename}: expected plain and textured Gouraud routines')
        for index, offset in enumerate(offsets):
            if depth_setup not in image[max(2048, offset-1024):offset]:
                raise ValueError(f'{filename}: missing DQA=1/DQB=0 setup')
            words = struct.unpack_from('<90I', image, offset)
            end = words.index(0x4a780010)  # DPCS
            commands = [w for w in words[:end+1] if w & 0xfe000000 == 0x4a000000]
            expected = ([0x4a4ce012] if index else []) + [
                0x4a180001, 0x4a4a6012, 0x4a4c6012, 0x4a780010]
            if commands != expected:
                raise ValueError(f'{filename}: changed projection/plane/color ordering')
            # MTC2 to IR0 must only precede RTPS; no later write restores
            # the interpolation weight before DPCS.
            writes = [i for i, w in enumerate(words[:end+1])
                      if w & 0xffe0f800 == 0x48804000]
            if writes != [3]:
                raise ValueError(f'{filename}: unexpected IR0 write ordering')
            if 0xc9260010 not in words[:end]:  # LWC2 RGB,16(outside)
                raise ValueError(f'{filename}: missing outside endpoint RGB load')
            for instruction in (0x48c3a800, 0x48c2b000, 0x48c3b800):
                if instruction not in words[:end]:
                    raise ValueError(f'{filename}: missing inside endpoint FC setup')
            result.append({'program': program, 'sha256': digest,
                           'routine': 'clip_poly_gt' if index else 'clip_poly_g',
                           'edge_weight_write': hex(base + offset + 12 - 2048),
                           'commands': [hex(w) for w in commands],
                           'depth_cue': {'DQA': 1, 'DQB': 0},
                           'restores_edge_weight_after_projection': False})
    return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('data', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    results = audit(args.data)
    args.output.write_text(json.dumps(results, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(results)} authenticated original Gouraud color instruction sequences')
