#!/usr/bin/env python3
"""
Start qemu target
In order to allow for fast iterations on single tests.
"""
 
from pathlib import Path
import pytatoo
import shutil
import json
 
def main():
    """ main """
    shutil.copy(Path.cwd().joinpath("qemu-disk.qcow2"), Path.cwd().joinpath("qemu-disk-ut.qcow2"))
 
    config_file = 'qemu-config.json'
    temp_path = str(Path(__file__).resolve().parent.parent)
    qnx_ut = 'qnx_ut'
    os_name = 'linux'
    if qnx_ut in temp_path:
        os_name = 'qnx'
 
    logfile = 'logs/qemu.log'
    with open(config_file, encoding='utf8') as file:
        config_data = json.load(file)
        config_data = config_data["qemu"]
        logfile = config_data["logfile"]
    logfile_path = Path(logfile)
    logfile_path.parent.mkdir(exist_ok=True, parents=True)
    logfile_path.touch()
    qemu = pytatoo.QemuCtrl(config_file=config_file, os_name=os_name)
    qemu.start()
 
    input(f"Press 'Enter' to stop Qemu image...")
 
if __name__ == '__main__':
    main()