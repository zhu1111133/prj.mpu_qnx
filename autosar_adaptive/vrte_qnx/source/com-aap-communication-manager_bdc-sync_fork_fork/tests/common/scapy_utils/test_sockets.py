import socket
from enum import Enum
import struct

# Default sd port.
SD_PORT = 30490
# Default multicast ip.
MULTICAST_IP = '224.244.224.245'
# Max udp message.
MAX_UDP_SIZE = 65507

class TransportProtocol(Enum):
    """
    Transport protocol.
    """
    UDP = 0
    TCP = 1


class Socket:
    """
    Helper class to create and set the sockets in the correct state.
    """

    def __init__(self, addr, port, protocol = TransportProtocol.UDP, server = False, sd = False):
        if protocol == TransportProtocol.UDP:
            self.socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        else:
            self.socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

        if server == True or protocol == TransportProtocol.TCP:
            self.socket.bind((addr, port))

        if sd == True:
            group = socket.inet_aton(MULTICAST_IP)
            mreq = struct.pack('4sL', group, socket.INADDR_ANY)
            self.socket.setsockopt(socket.IPPROTO_IP, socket.IP_ADD_MEMBERSHIP, mreq)
            # does not receive multicast packets sent by itself
            self.socket.setsockopt(socket.IPPROTO_IP, socket.IP_MULTICAST_LOOP, 0)

        self.socket.setsockopt(socket.SOL_SOCKET, socket.SO_LINGER, struct.pack('ii', 1, 0))
        self.socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)

        if protocol == TransportProtocol.TCP and server == True:
            self.socket.listen()

        if protocol == TransportProtocol.UDP:
            self.flush()

    def flush(self):
        self.socket.settimeout(0.1)
        try:
            while True:
                socket.recv(MAX_UDP_SIZE)
        except:
            print("Done flushing!")

    def __del__(self):
        self.socket.close()


class GlobalSockets:
    """
    Global sockets. Usually the sd socket should be the same in every test.
    """
    sd = Socket(MULTICAST_IP, SD_PORT, TransportProtocol.UDP, True, True)
