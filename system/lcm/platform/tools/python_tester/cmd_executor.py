import json
import paramiko
import socket
import time

class CmdExecutor:
    ENV_CONFIG = (
        "export LD_LIBRARY_PATH=/opt/vrte/stm-project/lib:/opt/vrte/stm-generic/lib:/opt/vrte/usr/lib:/opt/vrte/lib:"
        "/usr/lib:/lib:/proc/boot:/opt/app/lib/ export PROCESSIDENTIFIER=lcm_tester_cmdline"
    )

    def __init__(self, executable_path, ip, username, password):
        self.ssh_client = paramiko.SSHClient()
        self.ssh_client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
        self.executable_path = executable_path
        self.ip = ip
        self.username = username
        self.password = password
        self.connected = False

    def Run(self, *args):
        print("Run -", " ".join(args))
        full_command = self._create_full_command(*args)
        result, output = self._run(full_command)
        return result, output

    def Reboot(self):
        self._wait_for_connect()
        self._reboot()

        print("Reboot - ssh disconnecting")
        self._wait_for_disconnect()
        print("Reboot - ssh disconnected")
        self._wait_for_connect()
        print("Reboot - ssh connected")

    def Send(self, *args):
        print("Send -", " ".join(args))
        full_command = self._create_full_command(*args)
        self._send(full_command)

    def Forward(self, *args):
        print("Forward -", " ".join(args))
        full_command = self._create_full_command(*args)
        return self._forward(full_command)

    def GetChannel(self):
        self._wait_for_connect()

        try:
            channel = self.ssh_client.invoke_shell()
            return channel
        except (paramiko.SSHException, socket.error) as e:
            print(f"GetChannel - Connection error: {e}")
            return None

    def WaitForRemote(self, channel):
        print("Remote - ssh disconnecting")
        try:
            output = ""
            while not output.endswith("Connection to 10.43.0.29 closed by remote host.\r\r\nConnection to 10.43.0.29 closed.\r\r\n# "):
                time.sleep(1)
                output += channel.recv(1024).decode('utf-8')
        except (paramiko.SSHException, socket.error) as e:
            print(f"WaitForRemote - Connection error: {e}")

        try:        
            print("Remote - ssh disconnected")
            self._login_remote(channel)
            print("Remote - ssh connected")
            channel.close()
        except (paramiko.SSHException, socket.error) as e:
            print(f"WaitForRemote - Connection error: {e}")

    def WaitFor(self):
        print("WaitFor - ssh disconnecting")
        self._wait_for_disconnect()
        print("WaitFor - ssh disconnected")
        self._wait_for_connect()
        print("WaitFor - ssh connected")

    def _login_remote(self, channel):
            login_done = False
            while not login_done:
                channel.send(f"export SOCK=/sock4 && ssh -o StrictHostKeyChecking=no {self.username}@10.43.0.29\n")
                time.sleep(1)
                output = ""
                i = 0
                while True:
                    time.sleep(0.3)
                    i = i + 1
                    # 10 min
                    if i > 2000:
                        print(f'unexpected data parsed, re-login again, output:{output}')
                        break

                    output += channel.recv(1024).decode('utf-8')

                    if output.endswith(" password: "):
                        login_done = True
                        break

                    if output.endswith(": Connection timed out\r\r\n# "):
                        break


            channel.send(f"{self.password}\n")
       
    def _close(self):
        self.ssh_client.close()

    def _wait_for_connect(self):
        if self.connected == True:
            return

        while True:
            try:
                self.ssh_client.connect(self.ip, username=self.username, password=self.password)
                self.connected = True
                break
            except (paramiko.SSHException, socket.error) as e:
                time.sleep(0.5)


    def _wait_for_disconnect(self):
        transport = self.ssh_client.get_transport()
        if transport is not None:
            transport.set_keepalive(1)  # 每1秒发送一次 keepalive        
        while transport:
            if transport.is_active():
                try:
                    # 尝试发送一个空的保持连接的数据
                    self.ssh_client.exec_command("echo")
                    time.sleep(0.5)
                except Exception as e:
                    print(f"Connection lost: {e}")
                    break
            else:
                break
            time.sleep(0.5)

        self.connected = False

    def _run(self, cmd):
        self._wait_for_connect()

        output = ""
        try:
            stdin, stdout, stderr = self.ssh_client.exec_command(cmd)
            output = stdout.read().decode()
            result = False
            if output:
                result = True

            stdin.close()
            stdout.close()
            stderr.close()
        except (paramiko.SSHException, socket.error) as e:
            print(f"_run - Connection error: {e}")
            result = False
        finally:
            return result, output

    def _send(self, cmd):
        self._wait_for_connect()

        try:
            stdin, stdout, stderr = self.ssh_client.exec_command(cmd)
            stdin.close()
            stdout.close()
            stderr.close()
        except (paramiko.SSHException, socket.error) as e:
            print(f"_send - Connection error: {e}")

    def _forward(self, cmd):
        self._wait_for_connect()

        try:
            channel = self.ssh_client.invoke_shell()

            self._login_remote(channel)

            output = ""
            while not output.endswith("# "):
                time.sleep(0.3)
                output += channel.recv(1024).decode('utf-8')

            channel.send(f"{cmd}\n")
            return channel
           
        except (paramiko.SSHException, socket.error) as e:
            print(f"_forward - Connection error: {e}")
            return None

    def _reboot(self):
        reboot_cmd = self._create_full_command("custom_reset", "set")
        while True:
            result, output = self._run(reboot_cmd)
            print(f"result:{result}, output:{output}")

            try:
                reset_result = json.loads(output)
                if reset_result["custom_reset"] == "OK":
                    break
            except Exception as e:
                print(f'reboot failed, try again output:{output}')
            time.sleep(1)

    def _create_full_command(self, *args):
        full_command = ";".join([self.ENV_CONFIG, self.executable_path])
        full_command += " "
        full_command += " ".join(args)
        return full_command