#!/usr/bin/env python
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.

from os import getcwd
from test_studioartifacts import *
import glob
import sys
from argparse import ArgumentParser
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parent.parent))

if __name__ == '__main__':
    parser = ArgumentParser()
    parser.add_argument("--overwrite", "-o",
                        action="store_true",
                        default=False,
                        help="Give this flag, if you want to update expected results."
                        )
    args = parser.parse_args()

    # collect the arxml files for the test from the repository
    arxmls = list(Path('tests/studioartifacts/crypto').glob('**/*.arxml'))

    if not vrte_fs_dsl_test(
            fc='CRYPTO.ecucfgdsl',
            dslpath='studioartifacts/dsls/CRYPTO.ecucfgdsl',
            expectedresults='tests'/'studioartifacts' /
        'dsls'/'expected_results'/'crypto1'/'crypto',
            arxmls=arxmls,
            overwrite=args.overwrite):
        sys.exit(-1)
