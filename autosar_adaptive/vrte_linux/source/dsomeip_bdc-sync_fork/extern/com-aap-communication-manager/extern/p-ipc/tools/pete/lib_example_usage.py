# Some example code / playground to see how we can use pete as a package
# and to check whether some functionality is working

import logging
import pete
from pete.lib.nfs_config import NfsConfig
from pete.lib.utils import Overwrite
import glob
import os

logging.basicConfig(level=logging.DEBUG)

tmp = {"name": "M0",
       "ip": "192.168.111.10",
       "port": 22,
       "username": "root",
       "password": ""
       }
machine_config = pete.lib.MachineConfig(tmp)

mynfs = pete.lib.FileInterfaceNfs(machine_config, NfsConfig.from_values(
    "/export/vm/qnx_vm_x86_64/machines/10/share", "/opt"))
mynfs.open()
mynfs.prepare_upload(
    "/home/crg2fe/git_azure_bosch_common/pete/pete/test/lib/file_interface_base/test_files",
    "/tmp")
mynfs.do_upload()
mynfs.close()

print("good bye")
