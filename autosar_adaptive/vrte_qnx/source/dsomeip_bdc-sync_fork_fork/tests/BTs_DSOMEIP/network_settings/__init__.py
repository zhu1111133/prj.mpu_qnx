"""
Common network settings for radar and fusion.
"""

MULTICAST_GROUP = '224.244.224.245'
MULTICAST_GROUP2 = '231.1.13.5'
RADAR_IP = '192.168.111.10'
FUSION_IP = '192.168.111.11'
RADAR_IP2 = '10.2.0.5'
FUSION_IP2 = '10.2.0.6'

SD_PORT = 30491
UDP_RADAR_PORT = 33111
TCP_RADAR_PORT = 33112
TCP_RADAR_PORT2 = 33114
UDP_FUSION_PORT = 5000
TCP_FUSION_PORT = 6000
TCP_FUSION_PORT2 = 7000

tcp_radar_address = (RADAR_IP, TCP_RADAR_PORT)
tcp_fusion_address = (FUSION_IP, TCP_FUSION_PORT)
udp_radar_address = (RADAR_IP, UDP_RADAR_PORT)
tcp_radar_address2 = (RADAR_IP2, TCP_RADAR_PORT2)
udp_radar_address_2 = (RADAR_IP2, UDP_RADAR_PORT)
udp_fusion_address = (FUSION_IP, UDP_FUSION_PORT)
udp_fusion_address2 = (FUSION_IP2, UDP_FUSION_PORT)
tcp_fusion_address2 = (FUSION_IP2, TCP_FUSION_PORT2)
sd_radar_address = (RADAR_IP, SD_PORT)
sd_radar_adress2 = (RADAR_IP2, SD_PORT)
sd_fusion_address = (FUSION_IP, SD_PORT)
sd_fusion_address2 = (FUSION_IP2, SD_PORT)
sd_multicast_address = (MULTICAST_GROUP, SD_PORT)
sd_multicast_address2 = (MULTICAST_GROUP2, SD_PORT)
# Fall, Kevin R., and W. Richard Stevens
# TCP/IP Illustrated, Volume 1: The Protocols. Addison-Wesley, 2011, 2nd edition.
# Section 10.10 Maximum UDP Datagram Size, p. 497
MAX_UDP_SIZE = 65507
MAX_TCP_SIZE = 65535
SOMEIP_HEADER = 16

# extra stuff for specific tests

CMD_RADAR_PORT = 33113
CMD_FUSION_PORT = 4000
UDP_RADAR_PORT1 = 33113
UDP_RADAR_PORT2 = 33112
UDP_FUSION_PORT1 = 4000

helper_radar_address = (RADAR_IP, CMD_RADAR_PORT)
udp_radar_address1 = (RADAR_IP, UDP_RADAR_PORT1)
udp_radar_address2 = (RADAR_IP, UDP_RADAR_PORT2)
udp_radar_address3 = (FUSION_IP, UDP_RADAR_PORT2)
