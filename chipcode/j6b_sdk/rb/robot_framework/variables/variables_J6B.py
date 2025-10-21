SSH_JUMPHOST = "J6B"
SSH_IP = "10.43.0.28"
VLAN_IPS = [SSH_IP]
USERNAME = "root"
PASSWORD = ""
SSH_JUMPHOST_USER = "False"

NAME = "Hobot-J6B"
PROCESSES = ["procnto-smp-instr", "secpolgenerate", "testinitrc", "slogger2", "pipe", "boardinfo", "devb-ufs", 
             "devc-ser8250-dw", "mqueue", "random", "wdtkick", "regmap", "fusa", "reboot_ipc", "pinctrl", "scmi", 
             "i2c-j6", "gpio", "spi-dwc-hobotj6x", "hb_mem_mgr", "hobot_smmu", "reset", "global_time", "videosys", 
             "camsys", "hb_a78_stl", "hb_a78_sbist", "mailbox", "interrupt", "rtc", "pps", "dumper", "io-sock", 
             "watchdog", "optee", "tee-supplicant-emu-rpmb", "hb_st_server", "sversion", "ptp", "bl31_log", "bpu", 
             "remoteproc", "hrut_remoteproc_timesync", "bootloader_log", "sh", "hrut_remoteproc_log", "slog2info", 
             "grep", "hobot_vspi", "hsm_log", "ddr_monitor", "devc-pty", "screen", "stl_service", "ksh", "qconn", 
             "sleep", "pidin"]
SYSTEM_LOG_LEVELS = ["SHUTDOWN", "CRITICAL", "ERROR", "WARNING"]
WHITELISTED_SLOG_ERRORS = [
                            # whitelist from smoke test
                            ]

NETWORKD_ADAPTERS = ["dwceqos0", "dwceqos1"]
CPU_CORES_COUNT = 6
CPU_TYPE = "Cortex-A55"
CPU_CORE_SPEED = "2000MHz"

Ping_Test_times_s = 10
Reboot_times = 10
Reboot_wait_time_s = "40s"

## define startup runtime limitation for test in seconds
STARTUP_RUNTIME_LIMIT = 10
## define for Ethernet Driver tests
ETH_BANDWIDTH_TEST = 300
ETH_BANDWIDTH_STRESS_TEST = 300
ETH_BANDWIDTH_HIGHLOAD_TEST = 300
OVERHEAD_IOPKT_LIMIT = 30
## define for the R/W tests, Mbit/s
EMMC_READ_RATE = 120
EMMC_WRITE_RATE = 50
# UFS storage device (primary storage on J6E platform)
UFS_READ_RATE = 800
UFS_WRITE_RATE = 400
UFS_DEVICE = "/dev/hd0"
# System partition for testing
SYSTEM_PARTITION = "/dev/qtd-system"
# Test directories on different partitions
TEST_DATA_DIRS = ["/userdata/", "/log/", "/app/", "/tmp/"]
NVME_READ_RATE = 1000
NVME_WRITE_RATE = 300
# NVME device name depends on the board, might need to be adapted
NVME_DEVICE = "/dev/hd1"
NVME_DEVICE_FS = "/dev/hd1t14"

## define for GPU tests
GPU_MAX_FPS = 680

## file path, adapt to your testbench environment
# target specific paths
TRACELOG_PATH = "/tmp/trace_startup.kev"
TEST_APP_PATH = "/tmp"

# testbench specific paths
TEST_SCP_LARGE_FILE = "C:\\mpc4\\robottest\\test.img"
TEST_SCP_LARGE_FILE_NAME = "test.img"
TESTBENCH_TOOL_PATH_WIN = "C:\\mpc4\\robottest\\windows\\"
TESTBENCH_TOOL_PATH_QNX = "C:\\mpc4\\robottest\\qnx\\"
TESTBENCH_TESTS_OUTPUT = "C:\\mpc4\\robottest\\output\\"
