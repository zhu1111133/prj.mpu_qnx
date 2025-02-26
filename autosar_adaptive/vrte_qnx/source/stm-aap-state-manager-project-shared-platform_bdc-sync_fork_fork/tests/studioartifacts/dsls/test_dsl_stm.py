#!/usr/bin/env python
# Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.

import glob, sys, configparser
from argparse import ArgumentParser
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parent.parent))
from test_studioartifacts import *

if __name__ == '__main__':
    parser = ArgumentParser()
    parser.add_argument("--overwrite", "-o",
                        action="store_true",
                        default=False,
                        help="Give this flag, if you want to update expected results."
    )
    args = parser.parse_args()

    # Parse conan information
    global conanbuildinfo
    conanbuildinfo = configparser.ConfigParser(allow_no_value=True)
    # To preserve case sensitivity
    conanbuildinfo.optionxform = str 
    if not conanbuildinfo.read('conanbuildinfo.txt'):
        raise RuntimeError('Could not load conanbuildinfo.txt!')

    key, value = conanbuildinfo['rootpath_stm-project-if'].popitem()
    arxmls = list(Path('tests/studioartifacts/dsls/test_project').glob('**/*.arxml'))
    arxmls.extend(Path(key.strip() + "/share/arxml").glob('**/*.arxml'))

    if not vrte_fs_dsl_test(
            fc='STM',
            dslpath=Path('studioartifacts/dsls/ar-21-11/STM.ecucfgdsl'),
            expectedresults=Path('tests/studioartifacts/dsls/expected_results'),
            arxmls=arxmls,
            overwrite=args.overwrite):
        sys.exit(-1)
