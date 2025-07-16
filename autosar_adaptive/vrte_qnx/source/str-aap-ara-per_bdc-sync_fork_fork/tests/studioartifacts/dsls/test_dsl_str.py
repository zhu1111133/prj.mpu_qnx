#!/usr/bin/env python
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.

import glob, sys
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

    # collect the arxml files for the test from the repository
    arxmls = list(Path('tests/studioartifacts/dsls/arxml').glob('**/*.arxml'))

    if not vrte_fs_dsl_test(
            fc='STR',
            dslpath=Path()/'studioartifacts'/'dsls'/'STR.ecucfgdsl',
            expectedresults=Path()/'tests'/'studioartifacts'/'dsls'/'expected_results'/'str',
            arxmls=arxmls,
            overwrite=args.overwrite):
        sys.exit(-1)