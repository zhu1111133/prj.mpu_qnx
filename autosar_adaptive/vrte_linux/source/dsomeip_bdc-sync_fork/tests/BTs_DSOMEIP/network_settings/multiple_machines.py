"""
Settings specific for testing using more than 2 clients/servers
Currently used in IT_DSOMEIP_MultiServiceInstance and IT_DSOMEIP_Multiclient_UDP
TODO: merge with fusion_fusion
"""

MULTICAST_GROUP = '224.244.224.245'
RADAR_IP = '192.168.111.10'
APP_FUSION_IP1 = '192.168.111.11'
APP_FUSION_IP2 = '192.168.111.12'

SD_PORT = 30491
UDP_RADAR_PORT = 33111
UDP_RADAR_PORT2 = 33112
UDP_FUSION_PORT = 5000

UDP_FUSION_MULTICAST_PORT = 5500

CMD_RADAR_PORT = 33113
CMD_FUSION_PORT = 4000

sd_multicast_address = (MULTICAST_GROUP, SD_PORT)
udp_multicast_address = (MULTICAST_GROUP, UDP_FUSION_MULTICAST_PORT)
udp_multicast_address2 = (MULTICAST_GROUP, UDP_RADAR_PORT2)
udp_radar_address = (RADAR_IP, UDP_RADAR_PORT)
sd_radar_address = (RADAR_IP, SD_PORT)
udp_fusion_address1 = (APP_FUSION_IP1, UDP_FUSION_PORT)
sd_fusion_address1 = (APP_FUSION_IP1, SD_PORT)
udp_fusion_address2 = (APP_FUSION_IP2, UDP_FUSION_PORT)
sd_fusion_address2 = (APP_FUSION_IP2, SD_PORT)

# Fall, Kevin R., and W. Richard Stevens
# TCP/IP Illustrated, Volume 1: The Protocols. Addison-Wesley, 2011, 2nd edition.
# Section 10.10 Maximum UDP Datagram Size, p. 497
MAX_UDP_SIZE = 65507
