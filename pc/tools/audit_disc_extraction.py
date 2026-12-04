"""Read-only ISO9660/Mode2 extraction comparison against the supplied disc."""
import collections
import argparse
import hashlib
import json
import pathlib
import struct

ROOT = pathlib.Path(__file__).resolve().parents[2]
DATA = ROOT / 'data'
IMAGE = DATA / 'Gran Turismo (USA).bin'

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recover-xa', action='store_true', help='Save complete Mode2 sectors as MUSIC.XA and STREAM.XA; preserve existing DAT files')
    args = parser.parse_args()
    report = {'image': str(IMAGE), 'files': []}
    with IMAGE.open('rb') as disc:
        def raw(lba):
            disc.seek(lba * 2352)
            sector = disc.read(2352)
            if len(sector) != 2352 or sector[:12] != b'\x00' + b'\xff'*10 + b'\x00' or sector[15] != 2:
                raise ValueError(f'Invalid Mode2 sector {lba}')
            return sector
        def payload(lba):
            return raw(lba)[24:2072]
        def record(b):
            return (struct.unpack_from('<I', b, 2)[0], struct.unpack_from('<I', b, 10)[0], b[25], b[33:33+b[32]])
        pvd = payload(16)
        assert pvd[:7] == b'\x01CD001\x01'
        report['volume'] = pvd[40:72].decode('ascii').strip()
        def walk(entry, prefix=''):
            lba, size, flags, name = entry
            data = b''.join(payload(lba+i) for i in range((size+2047)//2048))[:size]
            pos = 0
            while pos < len(data):
                n = data[pos]
                if not n:
                    pos = (pos//2048+1)*2048
                    continue
                child = record(data[pos:pos+n])
                pos += n
                if child[3] in (b'\x00', b'\x01'):
                    continue
                name = prefix + child[3].decode('ascii').split(';')[0]
                if child[2] & 2:
                    walk(child, name+'/')
                    continue
                lba, size, _, _ = child
                path = DATA / name
                h = hashlib.sha256()
                modes = collections.Counter()
                channels = collections.Counter()
                mismatches = 0
                first_difference = None
                remaining = size
                existing = path.open('rb') if path.exists() else None
                try:
                    for i in range((size+2047)//2048):
                        sector = raw(lba+i)
                        assert sector[16:20] == sector[20:24], (name, i, 'subheader mismatch')
                        modes['form2' if sector[18]&32 else 'form1'] += 1
                        if sector[18]&4:
                            channels[f'file={sector[16]},channel={sector[17]},coding={sector[19]:02x}'] += 1
                        chunk = sector[24:24+min(2048, remaining)]
                        h.update(chunk)
                        if existing and existing.read(len(chunk)) != chunk:
                            mismatches += 1
                            if first_difference is None:
                                first_difference = i
                        remaining -= len(chunk)
                finally:
                    if existing:
                        existing.close()
                item = dict(name=name, lba=lba, iso_size=size, extracted_size=path.stat().st_size if path.exists() else None,
                            sha256_2048=h.hexdigest(), differing_sectors=mismatches, first_different_sector=first_difference,
                            sector_forms=dict(modes), audio_channels=dict(channels))
                item['matches_2048_extraction'] = path.exists() and path.stat().st_size == size and mismatches == 0
                report['files'].append(item)
                print(json.dumps(item), flush=True)
                if args.recover_xa and name in ('MUSIC.DAT', 'STREAM.DAT'):
                    if not item['matches_2048_extraction']:
                        raise ValueError(f'{name} differs from disc; refusing recovery against mismatched assets')
                    target = path.with_suffix('.XA')
                    temporary = target.with_suffix('.XA.tmp')
                    full_hash = hashlib.sha256()
                    created = False
                    try:
                        with temporary.open('xb') as recovered:
                            created = True
                            for i in range((size+2047)//2048):
                                complete = raw(lba+i)[16:]
                                recovered.write(complete)
                                full_hash.update(complete)
                        with temporary.open('rb') as recovered:
                            if hashlib.file_digest(recovered, 'sha256').digest() != full_hash.digest():
                                raise ValueError(f'{name}: recovery readback failed')
                        if target.exists():
                            with target.open('rb') as previous:
                                if hashlib.file_digest(previous, 'sha256').digest() != full_hash.digest():
                                    raise ValueError(f'Refusing to overwrite different {target}')
                            temporary.unlink()
                        else:
                            temporary.rename(target)
                    except BaseException:
                        if created:
                            temporary.unlink(missing_ok=True)
                        raise
                    item['recovered_path'] = str(target)
                    item['recovered_size'] = target.stat().st_size
                    item['sha256_complete_mode2'] = full_hash.hexdigest()
                    print(f'Recovered and verified: {target} ({target.stat().st_size} bytes)', flush=True)
        walk(record(pvd[156:190]))
    out = ROOT / 'pc/test-output/disc-extraction-audit.json'
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(report, indent=2)+'\n', encoding='utf-8')
    print(f'Report: {out}')

if __name__ == '__main__':
    main()
