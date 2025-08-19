#
# Copyright (c) 2023 ETAS GmbH. All rights reserved.
#

import subprocess
import sys

from pathlib import Path

# execute all BTs by parallel execution of the bt_run.py scripts in all batch dirs
# determine all batch dirs
bt_dir = Path.cwd()
bt_dirs = [path for path in bt_dir.glob("bts?") if path.is_dir()]

bt_run_args = ['python3', '-u', 'bt_run.py'] + sys.argv[1:]
processes = []
for dir in bt_dirs:
   print(f"Executing BTs in directory: {str(dir)}")
   processes.append(subprocess.Popen(bt_run_args, cwd=dir))

print("Waiting for all BTs to terminate ...")
exitcodes = []
for process in processes:
   exitcodes.append(process.wait())

print("Parallel execution of all BTs finished.")
for i in range(len(exitcodes)):
   if exitcodes[i] != 0:
      print(f"ERROR: Tests in bts{i} failed!")

# collect results and logs
report_dir = bt_dir/'BTReports'
report_dir.mkdir(exist_ok = True)
log_dir = bt_dir/'logs'
log_dir.mkdir(exist_ok = True)

for dir in bt_dirs:
   subprocess.run(f'cp -af {dir}/BTReports/* BTReports', shell=True)
   (dir/'logs').rename(log_dir/dir.name)
