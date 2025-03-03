import os
from lib.machine_mgr_gen import MachineManager
from lib.utils import shell_cmd_local
from com.create_qemu_img import ImageBuilder

class MachineManagerVVC(MachineManager):

    def __init__(self, machines, base_dir, qnx_sdk_path) -> None:
        super().__init__(machines)
        self.baseDir = base_dir
        if qnx_sdk_path == "":
            raise Exception("QNX path cannot be empty, please specify valid qnxSDKPath via config")
        # TODO knowledge about arch, dep and build folder hard coded directly refactor
        self.image_builder = ImageBuilder(
            os.path.join(self.baseDir, "_build"),
            os.path.join(self.baseDir, "_build", "tests", "common", "cfg"),
            qnx_sdk_path,
            "x86_64")

    def print(self, msg: str):
        prefix = "MMGR"
        print("%s - %s" % (prefix, msg), flush=True)

    def initialize_machines(self):
        for machine in self.machines:
            machine.emptyFiles()
        self.image_builder.clean_disc_images()

    def ensure_machines_up_and_connected(self):
        for machine in self.machines:
            machine.close()
            lastIpNum = int(machine.port)-2200 # TODO hack
            self.image_builder.create_image(lastIpNum, machine.files)
        shell_cmd_local("docker stop vvc_c_1 || echo")
        # launch docker with vvc in it
        # TODO variable path for _qemuimgs not hard coded and also _build not hard coded
        # TODO this following cmd only works for one, two or three instances. to increase the number more ports should be authorized e.g. -p 2213:2213
        shell_cmd_local("docker run --name vvc_c_1 -dt --rm -v %s/_build/_qemuimgs:/opti -v %s/_testing:/opt/logs --privileged --add-host=host.docker.internal:172.17.0.1 -p 2210:2210 -p 2211:2211 -p 2212:2212 rb-dtr.de.bosch.com/one-sil/vvc:plain-qnx" % (self.baseDir, self.baseDir))
        numberOfMachines = len(self.machines)
        # copy vvc cfg file to target
        # TODO variable path for _qemuimgs not hard coded and also _build not hard coded
        shell_cmd_local('cp %s/_build/tests/common/cfg/plain_qnx_detached%d.cfg %s/_build/_qemuimgs' % (self.baseDir, numberOfMachines, self.baseDir))
        # launch vvc
        # TODO uses knowledge internal to vvc docker container refactor
        shell_cmd_local('docker exec -it vvc_c_1 /usr/local/bin/vvc -u -c  /opti/plain_qnx_detached%d.cfg' % numberOfMachines)
        for machine in self.machines:
            machine.connect()

    def shutdown_machines(self):
        for machine in self.machines:
            machine.close()
        shell_cmd_local("docker stop vvc_c_1 || echo")