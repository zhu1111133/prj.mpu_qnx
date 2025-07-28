import unittest
import logging
import paramiko
from pytatoo.machine_config import MachineConfig
from pytatoo.machine_client import MachineClient

class FcBlueprintTestCase(unittest.TestCase):
   logger = logging.getLogger(__name__)

   def setUp(self):
      print("setUp()")

      machine_configuration = {
        "name": "qemu",
        "ip": "127.0.0.1",
        "port": 2210,
        "username": "root",
        "password": "root",
      }
      machine_config = MachineConfig(machine_configuration)
      self.machine_client = MachineClient(machine_config)

   def tearDown(self):
      print("tearDown()")

      self.machine_client.close()

   def test_FcBlueprint(self):
      # Prove that file exists /opt/vrte/etc/startup_test.sh
      file_exists = False
      def find_startup_script(line):
         nonlocal file_exists
         if line == 'startup_test.sh':
            self.logger.info("Found startup_test.sh")
            file_exists = True

      self.machine_client.execute('ls /opt/vrte/etc', None)

      assert file_exists