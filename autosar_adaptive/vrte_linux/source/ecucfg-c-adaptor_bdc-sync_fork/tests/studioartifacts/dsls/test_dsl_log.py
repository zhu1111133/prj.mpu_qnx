#!/usr/bin/env python
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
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
        fc="DLTD",
        dslpath=Path() / "src/ecucfgdsl/LOG_MACHINE.ecucfgdsl",
        expectedresults=DSL_TEST_PATH / "dsls/expected_results/log_machine",
        arxmls=arxmls,
        overwrite=args.overwrite,
    ):
        sys.exit(-1)

    if not vrte_fs_dsl_test(
        fc="LOG",
        dslpath=Path() / "src/ecucfgdsl/LOG_SWCL.ecucfgdsl",
        expectedresults=DSL_TEST_PATH / "dsls/expected_results/log_swcl",
        arxmls=arxmls,
        overwrite=args.overwrite,
    ):
        sys.exit(-1)
