#!/usr/bin/env python3

# Based on https://stackoverflow.com/a/43545026

import sys
import re
from pathlib import Path


def main(input_file: Path):
    with open(input_file, 'r') as inp:
        content16 = inp.read()
        content10 = re.sub('(0x[\dA-Fa-f]+)', lambda m : str(int(m.group(1), 16)), content16)
    output_file = input_file.parent / ('_dec_' + input_file.name)
    with open(output_file, 'w') as outp:
        outp.write(content10)


if __name__ == "__main__":
    main(Path(sys.argv[1]))
