"""Package the Windows release zip from an existing Release build.

Runs `cmake --install` on pc/build (Release) into a staging folder and zips it
as pc/dist/turismo-windows-x86-YYYYMMDD.zip with a top-level turismo/ folder:
turismo.exe, turismo-setup.exe, SDL3.dll, README.txt, SDL3-LICENSE.txt and an
empty data/ folder (data/README.txt). Build first with tools/build.py.
"""
import argparse
import datetime
import os
import pathlib
import shutil
import subprocess
import zipfile

ROOT = pathlib.Path(__file__).resolve().parents[2]
EXPECTED = {'turismo.exe', 'turismo-setup.exe', 'SDL3.dll', 'README.txt', 'SDL3-LICENSE.txt', 'data/README.txt'}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', default=str(ROOT / 'pc/build'), help='CMake build directory (default pc/build)')
    parser.add_argument('--output', help='Zip path (default pc/dist/turismo-windows-x86-<today>.zip)')
    args = parser.parse_args()
    cmake = pathlib.Path('C:/Program Files/CMake/bin/cmake.exe')
    if not cmake.is_file():
        cmake = pathlib.Path(shutil.which('cmake') or 'cmake')
    env = {key.upper(): value for key, value in os.environ.items()}
    stage = ROOT / 'pc/dist/stage'
    if stage.exists():
        shutil.rmtree(stage)
    prefix = stage / 'turismo'
    subprocess.run([str(cmake), '--install', args.build, '--config', 'Release', '--prefix', str(prefix)], env=env, check=True)
    files = {path.relative_to(prefix).as_posix() for path in prefix.rglob('*') if path.is_file()}
    if files != EXPECTED:
        raise SystemExit(f'Unexpected release contents: missing {sorted(EXPECTED - files)}, extra {sorted(files - EXPECTED)}')
    output = pathlib.Path(args.output) if args.output else ROOT / f'pc/dist/turismo-windows-x86-{datetime.date.today():%Y%m%d}.zip'
    output.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(output, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as archive:
        for name in sorted(files):
            archive.write(prefix / name, f'turismo/{name}')
    shutil.rmtree(stage)
    print(output)
    with zipfile.ZipFile(output) as archive:
        for info in archive.infolist():
            print(f'{info.file_size:>10}  {info.filename}')


if __name__ == '__main__':
    main()
