import Config

# #############################        DoIP communication data unit        #####################################
# DoIP
# Header Structure: ProtocolVersion(1 byte)+ InverseProtocolVersion(1 byte)+ PayloadType(2 bytes)+
#                   PayloadLength(4 bytes)+ Payload(...)
# Payload format : SourceAddress()+ TargetAddress(optional,) + message(optional ) + ACTISO+ ACTOEM

# 0000:

DOIP_GENERIC_NEGATIVE_ACKNOWLEDGE = DOIP_NARP = 0x0000
DOIP_VEHICLE_ID_REQUEST = 0x0001
DOIP_VEHICLE_ID_REQUEST_W_EID = 0x0002
DOIP_VEHICLE_ID_REQUEST_W_VIN = 0x0003
DOIP_VEHICLE_ANNOUNCEMENT_ID_RESPONSE = 0x0004

# Payload format of ROUTING_ACTIVATION_REQUEST: SourceAddress(2 bytes) + ActivationType(1 byte) +
# ISO_Reserved(4 bytes, default 0x00000000) + OEM_Reserved(optional, 4 bytes)
DOIP_ROUTING_ACTIVATION_REQUEST = DOIP_RAREQ = 0x0005
DOIP_ROUTING_ACTIVATION_RESPONSE = DOIP_RARSP = 0x0006

DOIP_ALIVE_CHECK_REQUEST = DOIP_ACREQ = 0x0007
DOIP_ALIVE_CHECK_RESPONSE = DOIP_ACRSP = 0x0008

# 0x009-0x4000: Reserved by ISO13400
DOIP_ENTITY_STATUS_REQUEST = DOIP_ESREQ = 0x4001
DOIP_ENTITY_STATUS_RESPONSE = DOIP_ESRSP = 0x4002

DOIP_DIAGNOSTIC_POWER_MODE_INFO_REQUEST = DOIP_DPMIREQ = 0x4003
DOIP_DIAGNOSTIC_POWER_MODE_INFO_RESPONSE = DOIP_DPMIREQ = 0x4004

# 0x4005-0x8000 Reserved by ISO13400

DOIP_DIAGNOSTIC_MESSAGE = DOIP_UDS = 0x8001
DOIP_DIAGNOSTIC_POSITIVE_ACKNOWLEDGE = DOIP_UDS_ACK = 0x8002
DOIP_DIAGNOSTIC_NEGATIVE_ACKNOWLEDGE = DOIP_UDS_NACK = 0x8003

# 0x8004-0xEFFF Reserved by ISO13400
# 0xF000-0xFFFF Reserved for manufacturer-specific use

# ProtocolVersion
PROTOCOL_VERSION = DOIP_PV = Config.DOIP_VERSION.value
# InverseProtocolVersion
INVERSE_PROTOCOL_VERSION = DOIP_IPV = ~Config.DOIP_VERSION.value & 0xFF     # & 0xFF or python recognize it as negative int

list_protocolversion = [2,DOIP_PV]           # 01 02 03, 02 used to represent IS0 13400-2
list_inverseprotocolversion = [0xfd, DOIP_IPV]
list_payloadtype = [0x0000, 0x0001, 0x0002, 0x0003, 0x0004, \
                    DOIP_RAREQ, DOIP_RARSP, DOIP_ACREQ, DOIP_ACRSP, \
                    DOIP_ESREQ, DOIP_ESRSP, DOIP_DPMIREQ, DOIP_DPMIREQ, \
                    DOIP_UDS, DOIP_UDS_ACK, DOIP_UDS_NACK]

# Activation Type
DEFAULT_ACTIVATION = 0x00
WWH_OBD_ACTIVATION = '01'
ROUTING_ACTIVATION_RESPONSE_CODE = 0x10
# 0x02-0xDF ISO/SAE Reserved
CENTRAL_SECURITY_ACTIVATION = 'E0'
# 0xE1-0xFF OEM Specific

# mandatory(4 bytes) but has no use at the moment. ISO/SAE Reserved
ACTIVATION_SPACE_RESERVED_BY_ISO = ACTISO = 0x00000000
ACTIVATION_SPACE_RESERVED_BY_OEM = ACTOEM = 0x00000001  # optional(4 bytes), OEM_Reserved
