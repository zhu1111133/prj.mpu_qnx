#!/usr/bin/env python
# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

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
    MODEL_UPDATE_PATH = Path('src/generator/dia/CommunicationDeployment.java')

    # Test the model update with our normal DEXT file
    arxmls = PUBLISHED_ARXMLS.copy()
    arxmls.extend(Path('etc/ar-21-11').glob('**/*.arxml'))

    expectedresults = Path('tests/studioartifacts/modelupdate/expected_results/CommunicationDeployment')
    if not vrte_fs_modelupdate_test(
            test_name='CommunicationDeployment',
            modelupdatepath=MODEL_UPDATE_PATH,
            expectedresults=expectedresults,
            arxmls=arxmls,
            overwrite=args.overwrite):
        sys.exit(-1)
