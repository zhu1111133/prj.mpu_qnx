import logging
import sys
from pytatoo import RunBinaryTest
from pytatoo.test import PytestRunner

sys.path.append("tests/common/pytatoo")
from utils import specify_variant_store

LOGGER: logging.Logger = logging.getLogger(__name__)

class ComRunBinaryTests(RunBinaryTest):
    """Run COM Binary Tests"""

    def execute(self):
        """Prepare and run the tests."""
        # Just redirect to our custom run for now
        try:
            args = ["-x", "-c", "pytest_bt.ini"]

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
        self.arguments.add_argument("t", "test", help="Run single Binary Test", action="store", default=None)
        self.arguments.add_argument("c", "clean", help="Delete all existing test reports at the test report location prior to the test execution", action="store_true")


if __name__ == "__main__":
    specify_variant_store("./_bt/variant-store.tar.gz")
    ComRunBinaryTests().ara_dev_execute()
