############### FAKE ###############
#
# This module is only used for autodoc generation.
# It is necessary to stub the used functions to have a working import chain.
#
############### FAKE ###############

from enum import Enum

# Default sd port.
SD_PORT = 30490
# Default multicast ip.
MULTICAST_IP = '224.244.224.245'
# Max udp message.
MAX_UDP_SIZE = 65507

class TransportProtocol(Enum):
    UDP = 0
    TCP = 1


class Socket:
    def __init__(self, addr, port, protocol = TransportProtocol.UDP, server = False, sd = False):
        pass

    def flush(self):
        pass

    def __del__(self):
        pass


class GlobalSockets:
    sd = Socket(MULTICAST_IP, SD_PORT, TransportProtocol.UDP, True, True)
