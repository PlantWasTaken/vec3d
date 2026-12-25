
from pathlib import Path

ROOT = Path(".")
OUTPUT = Path("repo_headers.txt")

EXCLUDED_DIRS = {
    ".git", ".vscode", "build", "dist",
    "__pycache__", ".pytest_cache"
}

with OUTPUT.open("w", encoding="utf-8") as out:
    for path in sorted(ROOT.rglob("*.h")):
        if any(part in EXCLUDED_DIRS for part in path.parts):
            continue

        out.write(f"\n{'=' * 80}\n")
        out.write(f"HEADER: {path.as_posix()}\n")
        out.write(f"{'=' * 80}\n\n")

        try:
            out.write(path.read_text(encoding="utf-8"))
        except (UnicodeDecodeError, OSError) as error:
            out.write(f"[Could not read file: {error}]\n")

    makefile = ROOT / "Makefile"
    if makefile.exists():
        out.write("\n" + "=" * 80 + "\n")
        out.write("FILE: Makefile\n")
        out.write("=" * 80 + "\n\n")
        out.write(makefile.read_text(encoding="utf-8"))

print(f"Header dump written to {OUTPUT}")
