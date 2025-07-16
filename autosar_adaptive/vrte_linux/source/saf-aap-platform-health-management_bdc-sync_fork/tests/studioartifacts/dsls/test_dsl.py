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
    arxmls = list(Path("tests/studioartifacts/testproject").glob('*.arxml'))

    phm_result = vrte_fs_dsl_test(
            fc="PHM", # i.e. 'FC name',
            dslpath=Path("studioartifacts/ar-21-11/dsls/PHM.ecucfgdsl"),
            expectedresults=Path("tests/studioartifacts/dsls/expected_results/PHM"),
            arxmls=arxmls,
            overwrite=args.overwrite)

    phmcore_result = vrte_fs_dsl_test(
            fc="PHMCORE", # i.e. 'FC name',
            dslpath=Path("studioartifacts/ar-21-11/dsls/PHMCORE.ecucfgdsl"),
            expectedresults=Path("tests/studioartifacts/dsls/expected_results/PHMCORE"),
            arxmls=arxmls,
            overwrite=args.overwrite)
    
    if not phm_result or not phmcore_result:
        sys.exit(-1)
