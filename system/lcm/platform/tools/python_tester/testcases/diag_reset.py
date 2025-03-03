import json
import time

class TestCaseDiagReset:
    def test_diag_hard_reset(self, executor):
        print("diag hard reset: testing")
        self._test_diag_reset(executor, True)
        executor.WaitFor()
        print("diag hard reset: pass")
        return True

    def test_diag_soft_reset(self, executor):
        print("diag soft reset: testing")
        self._test_diag_reset(executor, False)
        executor.WaitFor()
        print("diag soft reset: pass")
        return True

    def _build_context(self, executor):
        channel = executor.GetChannel()
        i = 0
        while True:
            i = i + 1
            channel.send(f"export SOCK=/sock4 && /opt/app/diag/bin/DiagTester\n")
            output = ""
            while not output.endswith("[DOIP TX] "):
                time.sleep(0.3)
                output += channel.recv(1024).decode('utf-8')

            # retry
            if "[DOIP_EstablishTCPConnection] Connection to remote failed" in output:
                self._quit(channel)
                time.sleep(1)

                if i > 10:
                    print(f'diag tester run failed:{output}')
                    executor.Reboot()
                    channel = executor.GetChannel()
                    i = 0

            else:
                break
        return channel

    def _input(self, channel, command):
        channel.send(command + "\n")
        output = ""        
        while not output.endswith("[DOIP TX] "):
            time.sleep(0.3)
            output += channel.recv(1024).decode('utf-8')
        # print(output)

    def _quit(self, channel):
        channel.send(f"q\n")

    def _test_diag_reset(self, executor, is_hard):
        channel = self._build_context(executor)
        self._input(channel, f"2761")
        self._input(channel, f"1060")
        self._input(channel, f"2efdda0000")
        if is_hard:
            self._input(channel, f"1101")
        else:
            self._input(channel, f"1103")
        
        self._quit(channel)
