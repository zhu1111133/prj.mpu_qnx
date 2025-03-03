import logging
from enum import Enum

log_level = logging.WARNING

target_ip = "192.168.69.11" # test bench please use this ip
# target_ip = "192.168.69.8" # real vehicle please use this ip
target_port = 13400
target_phy_addr = 0x0400
target_func_addr = 0xE400

tester_ip = "192.168.69.71"
tester_addr = 0x0E80

P2_CLIENT = 0.2         # sec
P2_CLIENT_STAR = 5.01   # sec

tester_present_flag = True
tester_present_interval = 2     # sec, period of 3E80

DOIP_DIAGNOSTIC_MESSAGE_CONFIRMATION = 2    # sec, interval between 8001 and 8002/8003
DOIP_ROUTING_ACTIVATION_INTERVAL = 5        # sec, interval between req and resp of routing activation

class ProtocolVersion(Enum):
    V2 = 0x02
    V3 = 0x03

DOIP_VERSION = ProtocolVersion.V3        # only support 2 or 3

unlock_key_length = \
{
    0x02 : 16,
    0x12 : 16,
    0x62 : 450
}
