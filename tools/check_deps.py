#!/usr/bin/env python3
"""check_deps.py - enforces the one-way dependency rule between engine modules.

Reads tools/module_deps.txt, scans every .h/.cpp under engine/<module>/ for lines like
    #include "other_module/file.h"
and fails if `other_module` is not allowed for that module. Also fails if a folder under
engine/ is missing from the table (a new module must be registered on purpose).

Usage: python check_deps.py <repo root>
"""
import re
import sys
from pathlib import Path

INCLUDE = re.compile(r'^\s*#\s*include\s+"([A-Za-z0-9_]+)/')


def load_table(path):
    table = {}
    for raw in path.read_text().splitlines():
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        name, _, allowed = line.partition(":")
        table[name.strip()] = set(allowed.split())
    return table


def main():
    root = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).resolve().parent.parent
    table = load_table(root / "tools" / "module_deps.txt")
    problems = []

    for module_dir in sorted(p for p in (root / "engine").iterdir() if p.is_dir()):
        name = module_dir.name
        if name not in table:
            problems.append(f"engine/{name}/ is not listed in tools/module_deps.txt")
            continue
        for src in sorted(list(module_dir.rglob("*.h")) + list(module_dir.rglob("*.cpp"))):
            for number, line in enumerate(src.read_text(errors="replace").splitlines(), 1):
                m = INCLUDE.match(line)
                if not m:
                    continue
                target = m.group(1)
                if target in table and target != name and target not in table[name]:
                    problems.append(
                        f"{src.relative_to(root)}:{number}: module '{name}' must not include "
                        f"'{target}' (allowed: {', '.join(sorted(table[name])) or 'nothing'})")

    if problems:
        print("Dependency rule violations:")
        for p in problems:
            print("  " + p)
        return 1
    print(f"dependency rules OK ({len(table)} modules)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
