#!/usr/bin/env python
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.

import glob, sys
from argparse import ArgumentParser
from pathlib import Path
from file_compare import FileCompare
sys.path.append(str(Path(__file__).resolve().parent.parent))
from test_studioartifacts import *

def compare_common_ecucfgdsl_section(phm_cfg_path, phmcore_cfg_path) -> bool:
    """
    Function to compare the common ecucfgdsl section between PHM.ecucfgdsl and PHMCORE.ecucfgdsl
    
    :param: phm_cfg_path: Path to PHM.ecucfgdsl
    :param: phmcore_cfg_path: Path to PHMCORE.ecucfgdsl
    """
    PATTERN= 'Common part between PHMCORE.ecucfgdsl and PHM.ecucfgdsl'
    BEGIN_PATTERN = 'BEGIN: ' + PATTERN
    END_PATTERN = 'END: ' + PATTERN
    return FileCompare(phm_cfg_path, phmcore_cfg_path, BEGIN_PATTERN, END_PATTERN).compare()

if __name__ == '__main__':
    parser = ArgumentParser()
    parser.add_argument("--overwrite", "-o",
                        action="store_true",
                        default=False,
                        help="Give this flag, if you want to update expected results."
    )
    args = parser.parse_args()

    # collect the arxml files for the test from the repository
    arxmls = list(Path("tests/studioartifacts/testproject").glob('**/*.arxml'))

    common_ecucfgdsl_verification_result = compare_common_ecucfgdsl_section(
           Path("studioartifacts/ar-21-11/dsls/PHM.ecucfgdsl"),
           Path("studioartifacts/ar-21-11/dsls/PHMCORE.ecucfgdsl"))
    
    if not common_ecucfgdsl_verification_result:
        print("ERROR ** Common ecucfgdsl section verification failed",file=sys.stderr)
        sys.exit(-1)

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
