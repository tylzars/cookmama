#!/usr/bin/env python3
"""report.py OBJDIFF REPORT: objdiff's progress report, without its slow comparison of very many data sections.

objdiff compares each data section of a unit with the original's one block, which takes minutes for a file with thousands of them (one per
string). A linked (`complete`) unit with more than LIMIT gets a copy of its object, for the report only, whose .data sections are not marked
as loaded: objdiff leaves them out and counts their bytes as unmatched. tools/linked_data.py, run next, reads the object itself and counts
them only when the linked bytes are the ROM's. Every other unit, and the code of these, is compared as always."""
import json
import struct
import subprocess
import sys
from pathlib import Path

LIMIT = 1000


def without_data(obj):
    """(number of .data sections, the ELF file with their flags cleared)."""
    out = bytearray(obj)
    table, = struct.unpack_from("<I", obj, 0x20)
    entry, count, names = struct.unpack_from("<3H", obj, 0x2E)
    strings, = struct.unpack_from("<I", obj, table + names * entry + 0x10)
    found = 0
    for at in range(table, table + count * entry, entry):
        name = strings + struct.unpack_from("<I", obj, at)[0]
        if obj[name:obj.index(b"\0", name)] == b".data":
            struct.pack_into("<I", out, at + 8, 0)
            found += 1
    return found, bytes(out)


def main():
    objdiff, report = Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve()
    project = json.loads(Path("objdiff.json").read_text())
    folder = report.parent / "report"
    folder.mkdir(parents=True, exist_ok=True)
    for unit in project["units"]:
        for key in ("target_path", "base_path"):
            if unit.get(key):
                unit[key] = str(Path(unit[key]).resolve())
        base = Path(unit.get("base_path") or "")
        if unit.get("metadata", {}).get("complete") and base.is_file():
            found, copy = without_data(base.read_bytes())
            if found > LIMIT:
                print(f"report: {unit['name']}: {found} data sections, left to linked_data.py")
                path = folder / (unit["name"].replace("/", "_") + ".o")
                path.write_bytes(copy)
                unit["base_path"] = str(path)
    (folder / "objdiff.json").write_text(json.dumps(project))
    sys.exit(subprocess.run([objdiff, "report", "generate", "-p", folder, "-c", "combineTextSections=false", "-o", report]).returncode)


if __name__ == "__main__":
    main()
