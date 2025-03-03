These scripts are used to download extra Yocto tools for debugging and packet capture provided by SYS/BSP team and install them into a so-called "Scapy" image, that is actually a Yocto Linux image similar to the one used to run the AUTOSAR Adaptive instances.

# Download

On the development host:

```
./dev/debug/download_yocto_tools.sh
```

# Usage for capturing packets for debugging network binary tests

Add a fixture such as `tcpdump_machine_client_scapy_fs3` below to activate tcpdump capture in test module of interest, e.g. `tests/COMMON_BT/int/pytest/test_IT.py`:


```python
def test_run_IT_tests(test_name,
                      machine_config_fs1: AppConfig,
                      machine_client_fs1: MachineClient,
                      ssh_fs1: FileInterfaceSsh,
                      kill_apps_and_daemons_fs1,
                      machine_config_fs2: AppConfig,
                      machine_client_fs2: MachineClient,
                      ssh_fs2: FileInterfaceSsh,
                      kill_apps_and_daemons_fs2,
                      arapipcd_config: AppConfig,
                      someip_domain_gateway_config: AppConfig,
                      root_test_location
                      , tcpdump_machine_client_scapy_fs3 # needed for packet capture
                      ):
...
```

This will trigger the launch of a new machine Yocto Linux machine side by side with the 2 typical machines used for COM ITs.

To use the "Scapy" image containing the tcpdump, please ensure the Conan package for the image is actually installed, e.g. by:

```shell
./dev/bt/build/enter_container.sh
./dev/bt/build/bt_install_scapy_image.sh
exit
```

Then run the debugged test as usual, e.g.:

```shell
./dev/bt/run/enter_container.sh
pytest -c pytest_bt_int.ini tests/COMMON_BT/int/pytest/test_IT.py::test_run_IT_tests[IT_UDP]
exit
```

When running you will notice an additional (third) machine is started in the log and the Yocto tools including libpcap and tcpdump are installed in it:

```
...
INFO     pytatoo.qemu_ctrl:qemu_ctrl.py:394 Starting qemu (BSP image type vrte-yocto-scapy):
INFO     pytatoo.qemu_ctrl:qemu_ctrl.py:399 qemu-system-x86_64 -m 512 -smp 2 -kernel _bt/scapy/qemu/bzImage-scapy -drive if=none,file=_bt/scapy/qemu/rfs_08_24_2022__12_38_36.179750.qcow2,id=hda,format=qcow2 -device ide-hd,bus=ide.0,drive=hda -drive if=none,file=_bt/scapy/qemu/scapy-disk-tmp3.qcow2,id=hdb,format=qcow2 -device ide-hd,bus=ide.0,drive=hdb -append "root=/dev/hda console=ttyS0 net.ifnames=0" -netdev user,id=net0,net=192.168.115.0/24,hostfwd=tcp::2212-192.168.115.20:22,hostfwd=tcp::8012-192.168.115.20:8000,hostfwd=tcp::3492-192.168.115.20:3490,hostfwd=tcp::13412-192.168.115.20:13400, -device virtio-net,mac=52:54:00:12:34:85,netdev=net0 -netdev socket,id=net1,mcast=230.0.0.1:5432 -device virtio-net,mac=52:54:00:12:34:86,netdev=net1  -nographic 
INFO     pytatoo.qemu_ctrl:qemu_ctrl.py:403 Qemu device running.
INFO     pytatoo.qemu_ctrl:qemu_ctrl.py:372 Setting ip address according to config:
INFO     pytatoo.qemu_ctrl:qemu_ctrl.py:375    ifconfig eth0 192.168.115.20
INFO     pytatoo.qemu_ctrl:qemu_ctrl.py:378    ifconfig eth1 192.168.111.12
INFO     pytatoo.machine_client:machine_client.py:273 Getting os info: Linux 5.4.129-yocto-standard

INFO     root:conftest.py:115 Adding multicast route: route add -net 224.0.0.0 netmask 240.0.0.0 eth1
INFO     pytatoo.machine_client:machine_client.py:189 [qemu] COMMAND EXIT STATUS: 0
INFO     root:conftest.py:260 ./dev/debug/install_yocto_tools.sh 2212
INFO     root:conftest.py:262 Installing gdbserver (9.1) on root
Installing libreadline8 (8.0) on root
Installing libpcap1 (1.9.1) on root
Installing gdb (9.1) on root
Installing tcpdump (4.9.3) on root
Configuring libpcap1.
Configuring tcpdump.
Configuring gdbserver.
Configuring libreadline8.
Configuring gdb.
...
```

After the test session is done and you exited the test running container, inspect the result of the packet capture `./_test_reports/_bt_reports/pcap_scapy_fs3/tcpdump.cap` with e.g. `wireshark`:

```
wireshark ./_test_reports/_bt_reports/pcap_scapy_fs3/{test_module_name}/tcpdump.cap
```

![image](tcpdump_it_udp.png)
