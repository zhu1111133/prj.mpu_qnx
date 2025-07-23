#!/usr/bin/env python3
# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

import sys
from argparse import ArgumentParser
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent))
from test_studioartifacts import vrte_fs_dsl_test

DSL_TEST_PATH = Path() / "tests/studioartifacts"

if __name__ == "__main__":
    parser = ArgumentParser()
    parser.add_argument(
        "--overwrite",
        "-o",
        action="store_true",
        default=False,
        help="Give this flag, if you want to update expected results.",
    )
    args = parser.parse_args()

    arxmls = list(DSL_TEST_PATH.glob("**/*.arxml"))

    if not vrte_fs_dsl_test(
        fc="TSYNC",
        dslpath=Path() / "src/ecucfgdsl/TSYNC_MACHINE.ecucfgdsl",
        expectedresults=DSL_TEST_PATH / "dsls/expected_results",
        arxmls=arxmls,
        overwrite=args.overwrite,
    ):
        sys.exit(-1)
