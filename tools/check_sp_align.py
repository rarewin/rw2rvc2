#!/usr/bin/python3

import re
import sys

SP_ADDI_RE = re.compile(r"\baddi\s+sp\s*,\s*sp\s*,\s*([+-]?\d+)\b")


def check_file(path):
    checked = 0
    errors = 0
    with open(path, mode="rt", encoding="utf-8") as f:
        for lineno, line in enumerate(f, start=1):
            code = line.split("#", 1)[0]
            for m in SP_ADDI_RE.finditer(code):
                checked += 1
                imm = int(m.group(1))
                if imm % 16 != 0:
                    print(
                        f"{path}:{lineno}: sp adjustment {imm} is not 16-byte aligned: {code.strip()}",
                        file=sys.stderr,
                    )
                    errors += 1
    return checked, errors


def main():
    if len(sys.argv) < 2:
        print(f"Usage: {sys.argv[0]} <asm_file>...", file=sys.stderr)
        return 1

    total_checked = 0
    total_errors = 0
    for path in sys.argv[1:]:
        checked, errors = check_file(path)
        total_checked += checked
        total_errors += errors

    if total_checked == 0:
        print("No addi sp, sp, ... instructions found.", file=sys.stderr)
        return 1

    if total_errors > 0:
        return 1

    return 0


if __name__ == "__main__":
    sys.exit(main())
