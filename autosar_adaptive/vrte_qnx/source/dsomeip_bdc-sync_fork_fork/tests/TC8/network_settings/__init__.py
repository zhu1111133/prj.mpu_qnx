"""
Common network settings for TC8.
"""

MULTICAST_GROUP = '224.244.224.245'
DUT_IP = '192.168.111.11'
TESTER_IP = '192.168.111.10'

SD_PORT = 30490

FF00_0001_UDP_PORT = 30501  # No.01 UDP
FF00_0001_TCP_PORT = 30502  # No.01 TCP

FF01_0001_UDP_PORT = 30501  # No.02 UDP

FF01_0002_UDP_PORT = 30503  # No.03 UDP

FF02_0001_UDP_PORT = 30501  # No.04 UDP
FF02_0001_TCP_PORT = 30502  # No.04 TCP

FF02_0002_TCP_PORT = 30504  # No.05 TCP

FF00_0002_UDP_PORT = 30505  # No.06 UDP
FF00_0002_TCP_PORT = 30506  # No.06 TCP

FFF0_0001_UDP_PORT = 30500  # No.07 UDP

ff00_0001_udp_port_address = (TESTER_IP, FF00_0001_UDP_PORT)
ff01_0001_udp_port_address = (TESTER_IP, FF01_0001_UDP_PORT) 
fff0_0001_udp_port_address = (TESTER_IP, FFF0_0001_UDP_PORT) 

ff02_0001_tcp_port_connect_address = (DUT_IP, FF02_0001_TCP_PORT)
ff02_0001_tcp_port_address = (TESTER_IP, FF02_0001_TCP_PORT)

sd_unicast_address = (TESTER_IP, SD_PORT)
sd_multicast_address = (MULTICAST_GROUP, SD_PORT)
# Fall, Kevin R., and W. Richard Stevens
# TCP/IP Illustrated, Volume 1: The Protocols. Addison-Wesley, 2011, 2nd edition.
# Section 10.10 Maximum UDP Datagram Size, p. 497
MAX_UDP_SIZE = 65507
MAX_TCP_SIZE = 65535
SOMEIP_HEADER = 16
