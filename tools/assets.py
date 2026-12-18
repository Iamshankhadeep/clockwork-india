"""Prepare the terrain and text resources. No network access during rendering."""

import argparse
import hashlib
import json
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from urllib.parse import urlsplit

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build"
INPUTS = BUILD / "inputs"
ASSETS = BUILD / "assets"
CATALOGUE = ROOT / "tools" / "inputs.json"
OUTPUTS = ("relief.bin", "ladakh.bin", "labels.raw", "letters.bin")


def sha256(path):
    dig = hashlib.sha256()
    with path.open("rb") as stream:
        for part in iter(lambda: stream.read(1024 * 1024), b""):
            dig.update(part)
    return dig.hexdigest()


def fetch(name, entry, offline=False):
    """Keep a valid local copy and never promote a partial or changed download."""
    dest = INPUTS / name
    url = urlsplit(entry["url"])
    if (
        not dest.resolve().is_relative_to(INPUTS.resolve())
        or url.scheme != "https"
        or url.netloc not in {"raw.githubusercontent.com", "s3.amazonaws.com"}
    ):
        raise ValueError(f"Invalid input location for {name}")
    if dest.is_file() and sha256(dest) == entry["sha256"]:
        return
    if offline:
        raise ValueError(f"Missing or changed input {name}. Run make assets to fetch it.")
    dest.parent.mkdir(parents=True, exist_ok=True)
    print(f"Fetching {name}", flush=True)
    with tempfile.NamedTemporaryFile(dir=dest.parent, delete=False) as stream:
        tmp = Path(stream.name)
    try:
        subprocess.run(
            [
                "curl",
                "-q",
                "--fail",
                "--silent",
                "--show-error",
                "--location",
                "--proto",
                "=https",
                "--retry",
                "2",
                "--max-time",
                "120",
                "--max-filesize",
                "25000000",
                "--output",
                tmp,
                entry["url"],
            ],
            check=True,
        )
        if sha256(tmp) != entry["sha256"]:
            raise ValueError(
                f"Checksum mismatch for {name}. Inspect the upstream file before changing its digest."
            )
        tmp.replace(dest)
    finally:
        tmp.unlink(missing_ok=True)


def prepare(fonts, offline):
    use_system = fonts == "system"
    entries = json.loads(CATALOGUE.read_text(encoding="utf-8"))
    if use_system:
        entries = {k: v for k, v in entries.items() if not k.startswith("fonts/")}
    with ThreadPoolExecutor(max_workers=4) as pool:
        list(pool.map(lambda name: fetch(name, entries[name], offline), entries))
    print(
        f"Verified {len(entries)} inputs. Generating the map and {fonts} lettering.",
        flush=True,
    )
    import cartography
    import lettering

    ASSETS.mkdir(parents=True, exist_ok=True)
    # Finish all generators before replacing the previous set.
    with tempfile.TemporaryDirectory(dir=BUILD) as temp:
        stage = Path(temp)
        cartography.india(stage)
        cartography.passmesh(stage)
        lettering.generate(stage, use_system)
        manifest = {
            "fonts": fonts,
            "files": {name: sha256(stage / name) for name in OUTPUTS},
        }
        (stage / "checksums.json").write_text(
            json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
        )
        for name in (*OUTPUTS, "checksums.json"):
            (stage / name).replace(ASSETS / name)
    print("Ready in build/assets.")


def verify():
    """Return a content fingerprint for resumable encodes."""
    path = ASSETS / "checksums.json"
    if not path.is_file():
        raise ValueError("Resources are missing. Run make setup first.")
    recorded = json.loads(path.read_text(encoding="utf-8"))
    for name in OUTPUTS:
        part = ASSETS / name
        if not part.is_file() or recorded["files"].get(name) != sha256(part):
            raise ValueError(f"Missing or damaged {name}. Run make assets to rebuild.")
    return sha256(path)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--fonts", choices=("open", "system"), default="open")
    parser.add_argument(
        "--offline", action="store_true", help="use only already downloaded inputs"
    )
    parser.add_argument(
        "--verify", action="store_true", help="check generated files without rebuilding"
    )
    opts = parser.parse_args()
    if sys.version_info < (3, 10):
        parser.error("Python 3.10 or later is required.")
    try:
        if not opts.verify:
            prepare(opts.fonts, opts.offline)
        print("Verified asset set", verify())
    except (OSError, ValueError, subprocess.CalledProcessError, ImportError) as exc:
        parser.exit(1, f"assets: {exc}\n")


if __name__ == "__main__":
    main()
