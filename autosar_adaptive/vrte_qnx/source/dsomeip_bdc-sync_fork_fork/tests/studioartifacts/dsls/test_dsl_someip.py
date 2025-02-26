#!/usr/bin/env python
# Copyright 2023 DENSO Corporation. All rights reserved.

import sys
import pytest
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parent.parent))
from test_studioartifacts import *


def test_someip_dsl_arxml():
    # collect the arxml files for the test from the repository
    arxmls = list(Path('dsl/ar_21_11/').glob('**/*.arxml'))

    assert vrte_fs_dsl_test(
            dslpath=Path('dsl/ar_21_11/SOMEIP.ecucfgdsl'),
            expectedresults=Path('tests/studioartifacts/dsls/expected_results'),
            arxmls=arxmls,
            overwrite=False,
            check_output=True,
            include_pattern=[ 'someip_flatcfg.fbs', 'someip*flatcfg.json' ])


def collect_tests(CMakeLists_path: Path):
    result = []
    filtered_tests = []
    test_identifier = 'add_subdirectory('
    test_re = re.compile('^add_subdirectory\s*\(\s*"(.*)?"\s*\)')
    with open(CMakeLists_path) as cmakefile:
        for line in cmakefile:
            line = line.strip()
            match_result = re.match(test_re, line)
            if match_result:
                # extract test name
                test_name = match_result.group(1).strip()
                if any([filtered in test_name for filtered in filtered_tests]):
                    continue
                result.append(test_name)
    return sorted(result)


test_list = collect_tests('tests/BTs_DSOMEIP/CMakeLists.txt')
logger.info(test_list)


@pytest.mark.parametrize("test_name", test_list)
def test_someip_dsl_bts(test_name, basic_config):
    test_location = basic_config.bt_source_dir / test_name / 'cfg'
    # collect the arxml files for the test from the repository
    arxmls = list(Path(test_location).glob('**/*.arxml'))

    assert vrte_fs_dsl_test(
            dslpath=Path('dsl/ar_21_11/SOMEIP.ecucfgdsl'),
            working_dir=test_location / '_studioartifacts',
            expectedresults=test_location / 'expected_results',
            arxmls=arxmls,
            overwrite=False,
            check_output=True)
