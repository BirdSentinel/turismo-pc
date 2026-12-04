"""Inventory source-level porting work. Counts are lexical, not compiler results."""
import json
import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parents[2]
PATTERNS = {
    'assembly': r'\b(?:asm|__asm__)\s*(?:volatile\s*)?\(',
    'fixed_hardware_or_ram_address': r'0x(?:1[fF]80|[89aA][0-9a-fA-F]{3})[0-9a-fA-F]{4}\b',
    'explicit_int_cast': r'\(\s*(?:unsigned\s+)?int\s*\)',
}


def main():
    report = {'note': 'Lexical inventory only; integer casts are candidates, not proven pointer casts.', 'programs': {}}
    for folder in ['BOOT', 'GTOS', 'GTMENU', 'GTMAIN', 'GTEND', 'lib', 'crt']:
        files = list((ROOT / 'src' / folder).rglob('*.c'))
        asm = list((ROOT / 'src' / folder).rglob('*.s'))
        record = {'c_files': len(files), 'assembly_files': len(asm), 'findings': {}}
        for label, pattern in PATTERNS.items():
            findings = []
            for path in files:
                for number, line in enumerate(path.read_text().splitlines(), 1):
                    if re.search(pattern, line):
                        findings.append({'file': str(path.relative_to(ROOT)).replace('\\', '/'), 'line': number})
            record['findings'][label] = findings
        report['programs'][folder] = record
        print(f"{folder:7} {len(files):4} C files, {len(asm):3} assembly files, "
              f"{len(record['findings']['assembly']):4} inline-assembly sites")
    output = ROOT / 'pc/generated/native-audit.json'
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(json.dumps(report, indent=2) + '\n')


if __name__ == '__main__':
    main()
