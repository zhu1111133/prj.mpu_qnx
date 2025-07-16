import unittest
import logging
import os
import shutil
from asyncio.log import logger
from pathlib import Path
from pytatoo.target.connection_details import ConnectionDetails
from pytatoo import ConnectionDetails, ConnectionDetailsFactory
from pytatoo.target.process import Process
from pytatoo.target.process_configuration import ProcessConfiguration
from pytatoo.target.process_state import ProcessState
from pytatoo.ssh.ssh_client import SshClient
from asyncio.log import logger
from pathlib import Path, PosixPath
from pytatoo.util import Util
from pytatoo.variants import Variants
from pytatoo import FsRemoteScp


class SecOC_UT(unittest.TestCase):
    logger = logging.getLogger(__name__)
    fs_extra_path = "/opt/vrte/_bin"

    def setUp(self):
        print("setUp()")

        # restore variant data
        variants: Variants = Variants()
        variants.load_from_store(store_tar_gz_path=Path("variant-store.tar.gz"))

        # Define connection details using the pytatoo framework.
        connection_details: ConnectionDetails = ConnectionDetailsFactory() \
            .with_name('qemu') \
            .with_hostname('localhost') \
            .with_port(2210) \
            .with_credentials_from_variants() \
            .build()
        
        self.connection_details = connection_details
        
        self.ssh_client = SshClient(self.connection_details)
        self.ssh_client.connect() #Connect to an SSH server

    def tearDown(self):
        print("tearDown()")
        self.ssh_client.close() # Close the SSH client connection

    def test_SecOC_UT(self):

        # Execute UTs
        logger.info("\n=> Execute UTs")
        result = os.system(
            "sshpass -p 'root' ssh -o StrictHostKeyChecking=no -p 2210 root@localhost \"(cd /opt/vrte/share/test && ./run_all_ut_batches.sh)\""
        )
        logger.info("ssh run_all_ut_batches.sh returned value: %d ", result)

        # Collect intermediate files from target
        result1 = os.system(
            "sshpass -p 'root' scp -q -o StrictHostKeyChecking=no -P 2210 root@localhost:/opt/vrte/share/test/ut/*.xml _test_reports/ut_reports/"
        )
        logger.info("scp *.xml returned value: %d ", result1)
        result2 = os.system(
            "sshpass -p 'root' scp -q -o StrictHostKeyChecking=no -P 2210 root@localhost:/opt/vrte/share/test/ut/*.txt _test_reports/ut_reports/"
        )
        logger.info("scp *.txt returned value: %d ", result2)

        # do not end with sys.exit(1) in error case here because otherwise the
        # logfiles will not be copied
        if (result != 0) or (result1 != 0) or (result2 != 0):
            logger.error("ERROR in ut_run.py")
            assert False
