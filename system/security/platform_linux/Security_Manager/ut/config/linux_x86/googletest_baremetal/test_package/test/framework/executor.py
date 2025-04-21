from .config import Config, Host, Trace32, Qnx
from .machines.machine import QualificationMachine
from .machines.local_machine import LocalQualificationMachine
from .machines.remote_machine import RemoteConnection, RemoteQualificationMachine
from .machines.trace32_machine import Trace32QualificationMachine
from .utils.assertions import assert_path_exist


class Executor:
    config: Config
    machine: QualificationMachine

    def __init__(self, config: Config) -> None:
        self.config = config
        machine: QualificationMachine = None
        if type(config.machine) is Host:
            machine = LocalQualificationMachine()
        elif type(config.machine) is Trace32:
            machine = Trace32QualificationMachine(
                trace32_path=config.machine.simulator.executable_path,
                config_file=config.machine.simulator.config_file_path,
                cmm_file=config.machine.simulator.cmm_file_path,
                cpu=config.machine.cpu,
            )
        elif type(config.machine) is Qnx:
            machine = RemoteQualificationMachine(
                connection=RemoteConnection(
                    host=config.machine.host,
                    port=config.machine.port,
                    username=config.machine.username,
                    password=config.machine.password,
                )
            )
        if machine is None:
            raise RuntimeError(f"Unknown machine type: {type(config.machine)}")
        self.machine = machine

    def execute(self, *args):
        assert_path_exist(
            self.config.test_executable_path,
            f"Executable does not exist: {self.config.test_executable_path}",
        )
        return self.machine.execute(self.config.test_executable_path, *args)

    def download(self, *args):
        return self.machine.download(*args)
