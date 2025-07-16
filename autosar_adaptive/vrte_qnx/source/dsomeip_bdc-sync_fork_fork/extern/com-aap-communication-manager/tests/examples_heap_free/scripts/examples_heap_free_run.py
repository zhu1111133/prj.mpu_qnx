#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

import glob
import logging
import subprocess
import sys
from pytatoo import RunBinaryTest
from pytatoo.test import PytestRunner

sys.path.append("tests/common/pytatoo")
from utils import specify_variant_store

LOGGER: logging.Logger = logging.getLogger(__name__)

class ComRunHeapFreeExamples(RunBinaryTest):
    """Run examples for Heap Measurement"""

    def execute(self):
        """Prepare and run the tests."""
        # Just redirect to our custom run for now
        try:
            args = ["-x", "-c", "pytest_examples_heap_free.ini"]

            requested_test = self.arguments.get_argument("test")
            if requested_test is not None:
                args.append("-k")
                args.append(requested_test)
            if self.arguments.get_argument("clean"):
                args.append("--clean")

            PytestRunner.execute(args)
        except Exception as ex:
            LOGGER.warning('Test execution has failed: %s', ex)
            # Exiting with return code != 0 to indicate a test failure to the pipeline.
            sys.exit(1)

    def custom_arguments(self):
        """Define custom arguments for this script."""
        self.arguments.add_argument("t", "test", help="Run single example", action="store", default=None)
        self.arguments.add_argument("c", "clean", help="Delete all existing test reports at the test report location prior to the test execution", action="store_true")


if __name__ == "__main__":
    specify_variant_store("./_examples_heap_free/variant-store.tar.gz")
    ComRunHeapFreeExamples().ara_dev_execute()

    # Filter out duplicates from the heap measurement files
    heap_logs = glob.glob("_test_reports/_examples_heap_free_reports/*heap.log*")
    subprocess.run([sys.executable, "tools/heap_trace/heap_filter.py", *heap_logs])

    # Resolve the link symbols in the heap measurement files
    heap_logs = glob.glob("_test_reports/_examples_heap_free_reports/*filtered.log")
    subprocess.run([sys.executable, "tools/heap_trace/heap_convert.py", ".", *heap_logs])
