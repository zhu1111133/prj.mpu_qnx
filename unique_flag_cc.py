import json
import re
import argparse
from pathlib import Path
from collections import Counter

# Find flag-like tokens starting with '-' (up to whitespace)
FLAG_RE = re.compile(r'(?<!\S)-[^\s]+')

def is_valid_flag(tok: str) -> bool:
    # Your filters
    if tok.startswith("---"):
        return False
    if "," in tok:
        return False
    if "$" in tok:
        return False
    if "(" in tok or ")" in tok:
        return False
    if "-I" in tok: #-DKBUILD_MODNAME DKBUILD_BASENAME DINTERLEAVE  DQH_LOG_USER_CONTEXT_NAME
        return False
    if "-D__FILE_ID__" in tok:
        return False
    
    if "=" in tok:
        key, val = tok.split("=", 1)
        if val.startswith('"') or val.startswith("'") or val.startswith("/"):
            return False

    return True

def tokens_from_command_string(cmd: str):
    """
    Robust tokenization for compile_commands:
    We avoid shlex because compile_commands can contain odd escaping (\") etc.
    Instead:
      - First extract flag-looking segments using regex.
      - Then lightly trim trailing punctuation that often sticks (rare).
    """
    for t in FLAG_RE.findall(cmd):
        # strip common trailing separators (keep '=' and ':' because flags use them)
        t = t.rstrip(";")
        yield t

def tokens_from_arguments_list(args_list):
    """
    When compile_commands uses 'arguments': [ ... ] we can directly scan each arg.
    """
    for a in args_list:
        if isinstance(a, str) and a.startswith("-"):
            yield a

def main():
    ap = argparse.ArgumentParser(description="Extract unique flags from compile_commands.json")
    ap.add_argument("input", help="Path to compile_commands.json")
    ap.add_argument("--out", default="unique_flag.txt", help="Output file with 'count flag' (default: unique_flag.txt)")
    ap.add_argument("--out-only", default="", help="Optional output file with only flags (one per line)")
    args = ap.parse_args()

    inp = Path(args.input)
    if not inp.exists():
        print(f"ERROR: {inp} not found")
        return

    data = json.loads(inp.read_text(encoding="utf-8", errors="ignore"))

    counts = Counter()
    total_commands = 0

    for entry in data if isinstance(data, list) else []:
        if not isinstance(entry, dict):
            continue

        total_commands += 1

        # Prefer 'arguments' if present (cleanest)
        if "arguments" in entry and isinstance(entry["arguments"], list):
            for tok in tokens_from_arguments_list(entry["arguments"]):
                if is_valid_flag(tok):
                    counts[tok] += 1
            continue

        # Otherwise use 'command'
        cmd = entry.get("command", "")
        if isinstance(cmd, str) and cmd:
            for tok in tokens_from_command_string(cmd):
                if is_valid_flag(tok):
                    counts[tok] += 1

    # Write output sorted by count desc
    out_lines = [f"{cnt} {flag}" for flag, cnt in sorted(counts.items(), key=lambda x: (-x[1], x[0]))]
    Path(args.out).write_text("\n".join(out_lines) + ("\n" if out_lines else ""), encoding="utf-8")

    if args.out_only:
        only = "\n".join(sorted(counts.keys())) + ("\n" if counts else "")
        Path(args.out_only).write_text(only, encoding="utf-8")

    print(f"compile commands processed : {total_commands}")
    print(f"valid flags occurrences    : {sum(counts.values())}")
    print(f"unique flags               : {len(counts)}")

if __name__ == "__main__":
    main()