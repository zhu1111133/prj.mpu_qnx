# @copyright 2023 ETAS GmbH. All rights reserved.

import logging
import os
import subprocess
import sys
import time

from pytatoo import RunBinaryTest

LOGGER: logging.Logger = logging.getLogger(__name__)

NUMBER_OF_CPUS_PER_BATCH = 3

class DiaRunBinaryTests(RunBinaryTest):
    """ Execute binary tests implementation. """

    def execute(self):
        """ Run method. """
        LOGGER.info('Running DIA binary tests parallel.')

        # execute all BTs by parallel execution of the bt_run.py scripts in all batch dirs
        # determine all batch dirs
        bt_dirs = [path for path in self.paths.cwd.glob("bts?") if path.is_dir()]

        bt_run_args = ['python3', '-u', 'bt_run.py'] + sys.argv[1:]
        processes = []
        num_processes_to_start = len(bt_dirs)
        LOGGER.info(f"We have {num_processes_to_start} batches to execute.")
        processes_started = 0

        # scale the maximum number of parallel batches/processes according to CPUs available
        cpus = os.sched_getaffinity(0)
        max_num_parallel_processes = min(num_processes_to_start, max(len(cpus)//NUMBER_OF_CPUS_PER_BATCH, 1))
        LOGGER.info(f"We have {len(cpus)} cores available, so we will use {max_num_parallel_processes} parallel batches/processes.")

        while processes_started < num_processes_to_start:
            # determine number of prcesses running
            num_running_processes = 0
            for process in processes:
                if process.poll() is None:
                    num_running_processes += 1

            # start a new process, if we have not reached the maximum number of parallel processes
            if num_running_processes < max_num_parallel_processes:
                LOGGER.info('Executing BTs in directory: %s', str(bt_dirs[processes_started]))
                processes.append(subprocess.Popen(bt_run_args, cwd=bt_dirs[processes_started]))
                processes_started += 1

            time.sleep(7)

        LOGGER.info("Waiting for all BTs to terminate ...")
        exitcodes = []
        for process in processes:
            exitcodes.append(process.wait())

        LOGGER.info("Parallel execution of all BTs finished.")
        for i in range(len(exitcodes)):
            if exitcodes[i] != 0:
                LOGGER.info(f"ERROR: Tests in bts{i} failed!")

        # collect results and logs
        log_dir = self.paths.cwd/'_test_reports'/'bt_logs'
        log_dir.mkdir(exist_ok = True)

        for dir in bt_dirs:
            subprocess.run(f'cp -af {dir}/_test_reports/bt_reports/* _test_reports/bt_reports', shell=True)
            (dir/'_test_reports'/'bt_logs').rename(log_dir/dir.name)


if __name__ == '__main__':
    DiaRunBinaryTests().ara_dev_execute()
