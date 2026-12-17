"""Package the built Android library using each import format's layout."""
import argparse
import json
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile


def package(root, binary_dir):
    manifest = root / "manifest.json"
    entry = json.loads(manifest.read_text(encoding="utf-8"))["entry"]
    if not entry.endswith(".so") or Path(entry).name != entry:
        raise ValueError("Expected a root-level .so entry")
    library = binary_dir / entry
    if not library.is_file():
        raise FileNotFoundError(library)
    for filename, prefix in (("betterhud.mcmod", ""), ("betterhud.levipack", "betterhud/")):
        with ZipFile(root / filename, "w", ZIP_DEFLATED) as archive:
            archive.write(manifest, prefix + "manifest.json")
            archive.write(library, prefix + entry)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("binary_dir", type=Path)
    package(Path(__file__).resolve().parent, parser.parse_args().binary_dir)
