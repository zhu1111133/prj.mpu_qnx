class MachineManager:

    def __init__(self, machines) -> None:
        self.machines = machines

    def initialize_machines(self):
        for machine in self.machines:
            machine.connect()

    def shutdown_machines(self):
        pass

    def ensure_machines_up_and_connected(self):
        pass
