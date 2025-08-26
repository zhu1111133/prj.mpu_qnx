"""
Sockets used for receiving/sending data over the network
"""

import socket
import struct


class sd_socket_class:
    def __init__(self, sd_address, multicast_group):
        # Setup SD socket
        self.socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.socket.bind(sd_address)
        if multicast_group is not None:
            # Tell the operating system to add the socket to
            # the multicast group on all interfaces.
            group = socket.inet_aton(multicast_group)
            mreq = struct.pack('4sL', group, socket.INADDR_ANY)
            self.socket.setsockopt(socket.IPPROTO_IP, socket.IP_ADD_MEMBERSHIP, mreq)
    def __del__(self):
        self.socket.close()

class tcp_socket_class:
    def __init__(self, tcp_address):
        self.socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.socket.bind(tcp_address)
        self.socket.setsockopt(socket.SOL_SOCKET, socket.SO_LINGER, struct.pack('ii', 1, 0))
        self.socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        
    def __del__(self):
        self.socket.close()
    def close(self):
        self.socket.close()


class udp_socket_class:
    def __init__(self, udp_address):
        self.socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.socket.bind(udp_address)
    def __del__(self):
        self.socket.close()
