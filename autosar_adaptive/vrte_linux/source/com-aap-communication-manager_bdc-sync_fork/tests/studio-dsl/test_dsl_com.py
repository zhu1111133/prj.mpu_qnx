#!/usr/bin/env python
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.

import glob, sys
from argparse import ArgumentParser
from pathlib import Path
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
    arxmls = list(Path('tests/CTs/ConfigReader_CT/cfg').glob('**/*.arxml'))
    arxmls.extend(Path('tests/CTs/ConfigReader_CT/cfg').glob('**/*.hadl'))

    if not vrte_fs_dsl_test(
            fc='COM', # i.e. 'DIA_RBDIAG',
            dslpath=Path()/'source'/'someip'/'configReader'/'dsl'/'ar_21_11'/'COM.ecucfgdsl',
            expectedresults=Path()/'tests'/'studio-dsl'/'expected_results',
            arxmls=arxmls,
            overwrite=args.overwrite):
        sys.exit(-1)
