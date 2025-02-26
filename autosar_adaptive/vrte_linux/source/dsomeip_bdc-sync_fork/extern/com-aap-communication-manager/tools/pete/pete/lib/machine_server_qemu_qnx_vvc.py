# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************
"""
MachineServer implementation for deploying qemu qnx machines via VVC.
"""

import logging
import os
from os.path import join
from typing import List

from pete.lib.file_config import FileConfig
from pete.lib.qcow2_config import Qcow2Config

from .file_interface_qcow2_qnx import FileInterfaceQcow2Qnx
from .machine_config import MachineConfig
from .machine_server_base import MachineServerBase, TestConfig
from .token_replacer import TokenReplacer
from .utils import run_cmd

logger = logging.getLogger(__name__)


class MachineServerQemuQnxVvc(MachineServerBase):
    """
    Standalone machine server to provide QNX QEMU machines via VVC.

    VVC-specific requirements handled in this class:
    - copy a couple of missing libs and the mqueue daemon
    - provide a startup.sh script to start the mqueue daemon
    - provide a config file, which the VM uses to set its IP address
    - assemble the vvc config json

    Note that for now this machine server is hard-coded for x86_64.
    """

    def __init__(self, test_config: TestConfig):
        super().__init__(test_config)
        # TODO:
        # Many parts of the machine config are actually hard-coded.
        # At least assert for the known limitations for now.
        for i, machine_config in enumerate(test_config.machines_config.machines):
            check_ip = f"192.168.111.1{i}"
            if machine_config.ip != check_ip:
                raise ValueError(f"IP of machine no. {i} only supports setting {check_ip}.")
            check_port = f"221{i}"
            if machine_config.port != check_port:
                raise ValueError(f"SSH port of machine no. {i} only supports setting {check_port}.")
        # Info whether the machines are currently running or not
        self.running = False
        # We also need some templates to create vvc configs...
        self.templates_dir = os.path.join(os.path.dirname(__file__), "machine_server_qemu_qnx_vvc")
        # ... And a folder to store intermediate files to
        self.gen_dir = os.path.join(test_config.output_dir, "_gen_vvc")
        os.makedirs(self.gen_dir, exist_ok=True)
        # TODO: init script for qnx sourcing somewhere in json configs
        if "QNX_TARGET" not in os.environ or "QNX_HOST" not in os.environ:
            raise ValueError("QNX_HOST or QNX_TARGET not set, source the SDK env script to make it available.")
        self.qnx_host_dir = os.environ["QNX_HOST"]
        self.qnx_target_arch_dir = os.path.join(os.environ["QNX_TARGET"], "x86_64")

    def _pre_start_hook(self):
        logger.debug("Preparing VVC config")
        with open(join(self.templates_dir, "domain.cfg.in")) as file:
            domain_cfg_template = file.read()
        domain_cfgs: List[str] = []
        for machine_id in range(len(self.machine_clients)):
            token_replacer = TokenReplacer({"${machine_id}": str(machine_id)})
            domain_cfgs.append(token_replacer.replaceInString(domain_cfg_template))
        with open(join(self.templates_dir, "plain_qnx_detached.cfg.in")) as file:
            vvc_config = file.read()
        with open(join(self.gen_dir, "plain_qnx_detached.cfg"), "w") as file:
            token_replacer = TokenReplacer({"${domains}": ",\n".join(domain_cfgs)})
            file.write(token_replacer.replaceInString(vvc_config))

        logger.debug("Preparing images")
        qnx_lib_dir = os.path.join(self.qnx_target_arch_dir, "lib")
        qnx_usr_lib_dir = os.path.join(self.qnx_target_arch_dir, "usr", "lib")
        qnx_sbin_dir = os.path.join(self.qnx_target_arch_dir, "sbin")
        startup_file_path = os.path.join(self.templates_dir, "startup.sh")
        common_file_configs: List[FileConfig] = []
        items = [
            # qnx libs
            (os.path.join(qnx_usr_lib_dir, "libc++.so.1"), "/opt/vrte/lib"),
            (os.path.join(qnx_lib_dir, "libstdc++.so.6"), "/opt/vrte/lib"),
            (os.path.join(qnx_lib_dir, "libcatalog.so.1"), "/opt/vrte/lib"),
            # qnx binaries
            (os.path.join(qnx_sbin_dir, "mqueue"), "/opt/vrte/os-addons/bin"),
            # startup script
            (os.path.join(startup_file_path), "/opt/vrte/etc")
        ]
        for item in items:
            common_file_configs.append(FileConfig.from_values(item[0], item[1]))
        for machine_client, machine_config in zip(self.machine_clients, self.test_config.machines_config.machines):
            # Add common files we need on the target
            machine_config.files += common_file_configs
            token_replacer = TokenReplacer({"${machine_ip}": machine_config.ip})
            with open(os.path.join(self.templates_dir, "config.in")) as file:
                config_string = token_replacer.replaceInString(file.read())
            ip_last_part = machine_config.ip.split(".")[-1]
            config_file_path = os.path.join(self.gen_dir, f"{ip_last_part}", "config")
            os.makedirs(os.path.dirname(config_file_path), exist_ok=True)
            with open(config_file_path, "w") as file:
                file.write(config_string)
            machine_config.files.append(FileConfig.from_values(config_file_path, "/opt/sim/etc"))
            # Override the machine client's config to connect to localhost,
            # as we don't see the actual VMs' IP addresses outside of the docker container
            machine_client.ip = "localhost"
        self._do_upload()

    def _start_hook(self):
        logger.debug("Starting machines")
        # Launch docker with vvc in it
        port_forwardings: List[str] = []
        for machine_client in self.machine_clients:
            port_forwardings.append(f"-p {machine_client.port}:{machine_client.port}")
        docker_run_cmd = \
            "docker run --name vvc_c_1 -dt --rm " + \
            f"-v {self.gen_dir}:/opti -v {self.test_config.output_dir}:/opt/logs " + \
            "--privileged --add-host=host.docker.internal:172.17.0.1 " + \
            " ".join(port_forwardings) + " " + \
            "rb-dtr.de.bosch.com/one-sil/vvc:plain-qnx"
        run_cmd(docker_run_cmd.split(" "), print_output=True)
        # Launch vvc
        # shell_cmd_local('docker exec -it vvc_c_1 /usr/local/bin/vvc -u -c  /opti/plain_qnx_detached.cfg')
        run_cmd("docker exec vvc_c_1 /usr/local/bin/vvc -u -c /opti/plain_qnx_detached.cfg".split(" "),
                print_output=True)
        self.running = True

    def stop(self):
        logger.debug("Stopping machines")
        if self.running:
            run_cmd("docker stop vvc_c_1".split(" "))

    def _get_file_interface(self, machine_config: MachineConfig):
        """
        Parse the 'fileInterface' option from the machine server configuration.

        MachineServerQemuQnxVvc only supports "qcow2".
        """
        file_interface: str = self.test_config.machines_config.machine_server.file_interface
        if file_interface and file_interface != "qcow2":
            raise ValueError(
                f"Configured fileInterface \"{file_interface}\","
                "but MachineServerQemuQnxVvc only supports qcow2")

        ip_last_part = machine_config.ip.split(".")[-1]
        img_output_dir = os.path.join(self.gen_dir, f"{ip_last_part}", "img")
        qcow2_config = Qcow2Config.from_values(img_output_dir, self.qnx_host_dir)
        return FileInterfaceQcow2Qnx(machine_config, qcow2_config)
