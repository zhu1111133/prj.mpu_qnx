import logging
from pytatoo import RunBinaryTest
from pytatoo import PytestRunner
import sys
import argparse

rt_dir = './_rt'


def specify_variant_store(store_path: str) -> None:
    """Add the variant store to the program arguments if not already present."""
    if "-s" not in sys.argv and "--variant-store" not in sys.argv:
        sys.argv.insert(1, "--variant-store")
        sys.argv.insert(2, store_path)

class SomeipRunRobustnessTest(RunBinaryTest):
    def execute(self):
        try:
            stop_on_fail = self.arguments.get_argument('stop_on_fail')
            if stop_on_fail:
                args = ['-x', '-c', 'pytest_rt_scapy.ini']
            else:
                args = ['-c', 'pytest_rt_scapy.ini']

            launcher = self.arguments.get_argument('launcher')
            if launcher is not None:
                args.append(launcher)
            PytestRunner.execute(args)
        except Exception as e:
            logging.Logger(__name__).error(f'Test execution failed with error {e}')

    def custom_arguments(self):
        """Define custom arguments for this script"""
        self.arguments.add_argument('l', 'launcher', help='Run a specific launcher', action='store', default=None)
        self.arguments.add_argument('x', 'stop_on_fail', help='Whether to stop when the first test fails or continue the execution with the rest', action='store_true', default=False)


if __name__ == '__main__':
    specify_variant_store(f'{rt_dir}/variant-store.tar.gz')
    SomeipRunRobustnessTest().ara_dev_execute()