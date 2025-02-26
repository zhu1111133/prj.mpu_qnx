#!/usr/bin/env python
# @copyright 2022-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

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

    PUBLISHED_ARXMLS = list(Path('arxml/ar-21-11').glob('**/*.arxml'))
    DSL_PATH = Path('etc/ar-21-11/ARADIAGD.ecucfgdsl')

    # Test the DSL with our normal DEXT file
    arxmls = PUBLISHED_ARXMLS.copy()
    arxmls.extend(Path('etc/ar-21-11').glob('**/*.arxml'))
    expectedresults = Path('tests/studioartifacts/dsls/expected_results/aradiagd')
    if not vrte_fs_dsl_test(
            test_name='aradiagd',
            dslpath=DSL_PATH,
            expectedresults=expectedresults,
            arxmls=arxmls,
            overwrite=args.overwrite):
        sys.exit(-1)

    # Test our DSL with the minimal DEXT file
    arxmls = PUBLISHED_ARXMLS.copy()
    arxmls.extend(Path('tests/studioartifacts/dsls/aradiagd_minimal/input').glob('**/*.arxml'))
    expectedresults = Path('tests/studioartifacts/dsls/aradiagd_minimal/expected_results')
    if not vrte_fs_dsl_test(
            test_name='aradiagd_minimal',
            dslpath=DSL_PATH,
            expectedresults=expectedresults,
            arxmls=arxmls,
            overwrite=args.overwrite):
        sys.exit(-1)
