#!/usr/bin/env python3
'''
Script to remove unused class from generated SMC file (applicable for SMC v4.7.5)
'''
__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2023"

from pathlib import Path
import re

for child in Path('.').glob("*.cpp"):
    print('--------------------------------------------------- Postprocessing: ', child)
    content = child.read_text()
    content = re.sub('struct FsmDeferredEvent[\S\s]+?};', '//unused FsmDeferredEvent is removed by postprocessing', content)
    content = re.sub('std::list', 'bosch::vrte::stm::List', content)
    content = re.sub('<list>', '"bosch/vrte/stm/types.hpp"', content)
    child.write_text(content)
