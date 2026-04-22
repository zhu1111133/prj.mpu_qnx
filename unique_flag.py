#!/usr/bin/env python3
import re
from pathlib import Path
from collections import Counter

INPUT = Path("extract.txt")
OUTPUT = Path("unique_flag_new.txt")

# Candidate tokens: start with '-' and go until whitespace or '#'
FLAG_RE = re.compile(r'(?<!\S)-[^\s#]+')

def is_valid_flag(tok: str) -> bool:
    if tok.startswith("---"):
        return False
    if "," in tok:
        return False
    if "$" in tok:
        return False
    if "(" in tok or ")" in tok:
        return False
    return True

def main():
    if not INPUT.exists():
        print(f"ERROR: {INPUT} not found in {Path.cwd()}")
        return

    text = INPUT.read_text(encoding="utf-8", errors="ignore")

    # Find candidate '-' tokens
    candidates = FLAG_RE.findall(text)

    # Filter + unique
    filtered = [t for t in candidates if is_valid_flag(t)]

    counts = Counter(filtered)

    # Write: "<count> <flag>"
    # Sorted by count descending, then flag name
    lines = [f"{cnt} {flag}" for flag, cnt in sorted(counts.items(), key=lambda x: (-x[1], x[0]))]

    OUTPUT.write_text("\n".join(lines) + ("\n" if lines else ""), encoding="utf-8")

    # Debug
    print(f"Candidates found : {len(candidates)}")
    print(f"Valid flags      : {sum(counts.values())} (unique: {len(counts)})")

if __name__ == "__main__":
    main()
