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

    arxmls = list(Path('arxml/ar-21-11').glob('**/*.arxml'))
    arxmls.extend(Path('etc/ar-21-11').glob('**/*.arxml'))

    if not vrte_fs_dsl_test(
            test_name='LIBARADIAG',
            dslpath=Path()/'etc'/'ar-21-11'/'LIBARADIAG.ecucfgdsl',
            expectedresults=Path()/'tests'/'studioartifacts'/'dsls'/'expected_results'/'libaradiag',
            arxmls=arxmls,
            overwrite=args.overwrite):
        sys.exit(-1)
