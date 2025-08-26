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

    common_arxmls = list(Path('tests/common/arxmls/ar_21_11').glob('**/comon_elements.arxml'))

    # collect the arxml files for the test from the repository
    gateway_arxmls = list(Path('tests/VRTE_CT/GatewayFlatbufferReader_CT/cfg').glob('**/*.arxml'))
    gateway_arxmls.extend(Path('tests/VRTE_CT/GatewayFlatbufferReader_CT/cfg').glob('**/*.hadl'))
    gateway_arxmls.extend(common_arxmls)

    if not vrte_fs_dsl_test(
            fc='COM',
            dslpath=Path()/'source'/'someip'/'configReader'/'dsl'/'ar_21_11'/'COM.ecucfgdsl',
            expectedresults=Path()/'tests'/'studio-dsl'/'gateway_expected_results',
            arxmls=gateway_arxmls,
            overwrite=args.overwrite):
        sys.exit(-1)

    comclient_arxmls = list(Path('tests/VRTE_CT/ClientFlatbufferReader_CT/cfg').glob('**/*.arxml'))
    comclient_arxmls.extend(Path('tests/VRTE_CT/ClientFlatbufferReader_CT/cfg').glob('**/*.hadl'))
    comclient_arxmls.extend(common_arxmls)

    if not vrte_fs_dsl_test(
            fc='COMCLIENT',
            dslpath=Path()/'source'/'config'/'dsl'/'COMCLIENT.ecucfgdsl',
            expectedresults=Path()/'tests'/'studio-dsl'/'comclient_expected_results',
            arxmls=comclient_arxmls,
            overwrite=args.overwrite):
        sys.exit(-1)

    
