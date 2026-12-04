"""Verify native startup from an unrelated cwd, without touching user saves."""
import os
from pathlib import Path
import shutil
import subprocess
import tempfile


def main():
    root = Path(__file__).resolve().parents[2]
    release = root / "pc/build/Release/turismo.exe"
    env = {key.upper(): value for key, value in os.environ.items()}
    env.update(SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy",
               SDL_RENDER_DRIVER="software", SDL_JOYSTICK_HIDAPI="0",
               SDL_XINPUT_ENABLED="0", SDL_JOYSTICK_RAWINPUT="0",
               SDL_JOYSTICK_DIRECTINPUT="0", SDL_JOYSTICK_WGI="0")
    with tempfile.TemporaryDirectory(prefix="launch paths ", dir=root / "pc/test-output") as temporary:
        cwd = Path(temporary)
        # A stray data directory must not override the installation's data.
        (cwd / "data").mkdir()
        (cwd / "data/SYSTEM.DAT").write_bytes(b"not game data")

        def run(executable, *args, failure=False):
            result = subprocess.run([str(executable), *args], cwd=cwd,
                                    env=env, capture_output=True, text=True, timeout=120)
            print(result.stdout, end="")
            print(result.stderr, end="")
            if failure:
                assert result.returncode != 0 and "Missing data directory" in result.stderr
            else:
                assert result.returncode == 0 and "PASS:" in result.stdout, args

        run(release, "--boot-test")
        run(release, "--smoke-test")
        run(release, "--arcade-smoke-test")
        run(release, "--smoke-test", "--data", os.path.relpath(root / "data", cwd))
        run(release, "--smoke-test", "--data", "missing-data", failure=True)
        # Verify the delivered root layout even while the user's turismo.exe
        # is running. Own a unique temporary executable; never replace theirs.
        with tempfile.NamedTemporaryFile(prefix="turismo-launch-", suffix=".exe", dir=root, delete=False) as file:
            staged = Path(file.name)
        try:
            shutil.copyfile(release, staged)
            run(staged, "--boot-test")
            run(staged, "--smoke-test")
            run(staged, "--arcade-smoke-test")
        finally:
            staged.unlink()
        # A relocated install has neither pc/generated/assets nor the source
        # tree. Hard links avoid copying a gigabyte of read-only game assets;
        # deleting this temporary layout removes links, not the user's data.
        portable = cwd / "Hordozhat\u00f3 j\u00e1t\u00e9k"
        (portable / "data").mkdir(parents=True)
        shutil.copyfile(release, portable / "turismo.exe")
        shutil.copyfile(release.parent / "SDL3.dll", portable / "SDL3.dll")
        for source in (root / "data").iterdir():
            if source.is_file() and source.suffix.lower() not in {".bin", ".cue"}:
                os.link(source, portable / "data" / source.name)
        assert not (portable / "pc").exists()
        run(portable / "turismo.exe", "--smoke-test", "--save-file", str(cwd / "isolated.sav"))
        run(portable / "turismo.exe", "--arcade-smoke-test", "--save-file", str(cwd / "isolated.sav"))
    print("PASS: root/Release launch from unrelated cwd, original boot assets, explicit relative data and invalid override rejection")
    print("PASS: relocated Unicode install launches title and Arcade with only turismo.exe, SDL3.dll and extracted data")


if __name__ == "__main__":
    main()
