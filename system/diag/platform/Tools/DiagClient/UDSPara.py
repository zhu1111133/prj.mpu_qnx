################################################################################
#                             UDS DEFINITIONS
#################################################################################

# Parameter
P2 = 0.05  # unit: s
P2Ex = 5
S3Client = 4000  # tester side session timeout
S3Server = 5000  # server side session timeout

# DIAGNOSTIC_SESSION_CONTROL_REQUEST(DSC)
# format: <10><sub-function>
# service ID
DIAGNOSTIC_SESSION_CONTROL_REQUEST = DSC = '10'
# sub-function
# 0x00 : ISO/SAE Reserved
DEFAULT_SESSION = DS = '01'
PROGRAMMING_SESSION = PRGS = '02'
EXTENDED_DIAGNOSTIC_SESSION = EXTDS = '03'
SAFETY_SYSTEM_DIAGNOSTIC_SESSION = SSDS = '04'
# 0x05-0x3F : ISO/SAE Reserved
# 0x40-0x5F : vehicle manufacturer specific
# 0x60-0x7E : system supplier specific
CM_DIAGNOSTIC_SESSION = PRODS = '60'
CM_TUNER_MODULE_SESSION = TMS = '61'
# 0x7F : ISO/SAE Reserved

# Positive Response Message/Code (PRM/PRC)
# format: <0x50><sub-function><P2, optional><P2Ex, optional>
DIAGNOSTIC_SESSION_CONTROL_RESPONSE = DSCPR = '50'

# ECU RESET(ER)
# format: <11><sub-function>
# service ID:
ECU_RESET = ER = 0x11
# sub-function:
# 0x00 : ISO/SAE Reserved
HARD_RESET = HR = 0x01
KEY_OFF_ON_RESET = KOFFONR = 0x02
SOFT_RESET = SR = 0x03
ENABLE_RAPID_POWER_SHUTDOWN = ERPSD = 0x04
DISABLE_RAPID_POWER_SHUTDOWN = DRPSD = 0x05
# 0x06-0x3F : ISO/SAE Reserved
# 0x40-0x5F : ISO/SAE Reserved
# 0x60-0x7E : System Supplier Specific
# 0x7F : ISO/SAE Reserved

# Positive Response Message/Code (PRM/PRC)
# format: <0x51><sub-function><power down time -- present on ERPSD>
ECU_RESET_RESPONSE = ERPR = 0x51
# -------------------------------------------------------------------------------


# SECURITY ACCESS SERVICE(SA)
# format:  <27><REQUEST_SEED> or <27><SEND_KEY><security key value>
#        REQUEST_SEED : <0x01|0x03|0x05|0x07-0x7D>
#        SEND_KEY:      <0x02|0x04|0x06|0x08-0x7F>
# service ID:
SECURITY_ACCESS_SERVICE = SA = 0x27

SECURITY_LEV1_REQ_SEED = 0x01
SECURITY_LEV1_SEND_KEY = 0x02
SECURITY_LEV6_REQ_SEED = 0x11
SECURITY_LEV6_SEND_KEY = 0x12

SEC_CUST_LEV_RQS_LIST = [SECURITY_LEV1_REQ_SEED, SECURITY_LEV6_REQ_SEED]

# Positive Response Message/Code (PRM/PRC)
# format: <67><REQUEST_SEED><seed value> or <67><SEND_KEY>
SECURITY_ACCESS_RESPONSE = SAPR = '67'
# -------------------------------------------------------------------------------


# COMMUNICATION_CONTROL_SERVICE (CC)
# format: <28><sub-function/control type><communication type>
# service ID:
COMMUNICATION_CONTROL_SERVICE = CC = '28'
# sub-function/control type
ENABLE_RX_TX = ERXTX = '00'
ENABLE_RX_DISABLE_TX = ERXDTX = '01'
DISABLE_RX_ENABLE_TX = DRXETX = '02'
DISABLE_RX_TX = DRXTX = '03'
ENABLE_RX_DISABLE_TX_WITH_ENHANCED_ADDR_INFO = ERXDTXWEAI = '04'
ENABLE_RX_TX_WITH_ENHANCED_ADDR_INFO = ERXTXWEAI = '05'
# 0x06-0x3F : ISO/SAE Reserved
# 0x40-0x5F : Vehicle Manufacturer Specific
# 0x60-0x7E : System Supplier Specific
# 0x7F : ISO/SAE Reserved

# CC communication type
# bit 0-3(bit 0-1 encoding as below,bit 2-3 : ISO/SAE Reserved -- Keep it 0x0)
# 0x00: ISO/SAE Reserved
NORMAL_COMMUNICATION_MESSAGES = NCM = '01'
NETWORK_MANAGEMENT_COMMUNICATION_MESSAGES = NWMCM = '02'
NETWORK_MANAGEMENT_COMMUNICATION_MESSAGES_NORMAL_COMMUNICATION_MESSAGES = NWMCM_NCM = '03'
# bit 4-7, subnet number  (upper nibble) -- Sets the setting for the optional subnet number.
DISABLE_OR_ENABLE_SPECIFIED_COMMUNICATION_TYPE = DISENSCT = '0'
DISABLE_OR_ENABLE_SPECIFIC_SUBNET_ID_BY_SUBNET_NUMBER = DISENSSIVSN = '1'
# User should reset as needed. The above is defaulted to 1
DISABLE_OR_ENABLE_NETWORK_WHICH_REQUEST_IS_RECEIVED_ON_NODE = 'F'

# Positive Response Message/Code (PRM/PRC)
# format: <0x68><sub-function>
COMMUNICATION_CONTROL_RESPONSE = CCPR = '68'
# -------------------------------------------------------------------------------


# TESTER PRESENT
# format: <0x3E><Sub-function>
# service ID:
TESTER_PRESENT = TP = 0x3E
# sub-functions
ZERO_SUB_FUNCTION = ZSUBF = 0x80
# 0x01-0x7F ISO/SAE Reserved

# Positive Response Message/Code (PRM/PRC)
# format: <7E><sub-function>
TESTER_PRESENT_RESPONSE = TPPR = 0x7E
# -------------------------------------------------------------------------------


# REQUEST_DOWNLOAD
# format: <0x34><data format ID><address and length format ID><memory address><memory size>
REQUEST_DOWNLOAD = RD = '34'
DATA_FORMAT_ID = DFI_00 = '00'  # 00 is default, else vehicle manufacturer specific, no compression, no encryption
ADDRESS_AND_LENGTH_FORMAT_ID = ALFID = '44'  # 44 ff default. 4 bytes for address, 4 bytes for memory size
# Memory address and memory size length specified by ALFID

# TRANSFER_DATA
# format: 0x36 <TD (0x34)><Block sequence counter(block index)><data>
TRANSFER_DATA = TD = 0x36

# REQUEST_TRANSFER_EXIT
REQUEST_TRANSFER_EXIT = RTE = 0x37

# REQUEST_TRANSFER_EXIT
REQUEST_FILE_TRANSFER = RFT = 0x38
FILE_TRANSFER_MODE_DELETE_FILE =  0x02
FILE_TRANSFER_MODE_READ_FILE =  0x04
REQUEST_FILE_TRANSFER_MODE_POSI = 1
REQUEST_FILE_PATH_NAME_LEN_POSI = 2

# READ_DATA_BY_IDENTIFIER0x22
# format: <0x22><DID1>..<DIDn>
# service ID:
READ_DATA_BY_IDENTIFIER = RDBI = 0x22

# Positive Response Message/Code (PRM/PRC)
# format: <62><DID><DATA>
READ_DATA_BY_IDENTIFIER_RESPONSE = RDBIR = 0x62

# WRITE_DATA_BY_IDENTIFIER0x2E
# format:<2E><DID><DataRecord>
# service ID:
WRITE_DATA_BY_IDENTIFIER = WDBI = 0x2E

# Positive Response Message/Code (PRM/PRC)
# format: <6E><DID>
READ_DATA_BY_IDENTIFIER_RESPONSE = WDBIR = 0x6E

# Routine Control
# format: <31><Control Type><Routine ID>
# service ID:
ROUTINE_CONTROL = RC = 0x31
# Control Type
START_ROUTINE = STR = 0x01
STOP_ROUTINE = STPR = 0x02
REQUEST_ROUTINE_RESULTS = RRR = 0x03
# all else iso/sae reserved
# Routine ID
# ...

# Positive Response Message/Code (PRM/PRC)
# format: <71><Control Type><Routine ID><ROUTINE_RESULTS>
Routine_Control_RESPONSE = RCR = 0x71
# -------------------------------------------------------------------------------


# NEGATIVE RESPONSE MESSAGE/CODE (NRM/NRC)
# format: <7F><SID><NRC>
# ID
NEGATIVE_RESPONSE = 0x7F
# NRC
SUB_FUNCTION_NOT_SUPPORT = NRC12 = '12'
INCORRECT_MESSAGE_LENGTH_OR_INVALID_FORMAT = NRC13 = '13'
CONDITIONS_NOT_CORRECT = NRC22 = '22'
REQUEST_SEQUENCE_ERROR = NRC24 = '24'
REQUEST_OUT_OF_RANGE = NRC31 = '31'
SECURITY_ACCESS_DENIED = NRC33 = '33'
INVALID_KEY = NRC35 = '35'
EXCEEDED_NUMBER_OF_ATTEMPS = NRC36 = '36'
REQUIRED_TIME_DELAY_NOT_EXPIRED = NRC37 = '37'
GENERAL_PROGRAMMING_FAILURE = NRC72 = '72'
REQUEST_CORRECTLY_RECEIVED_RESPONSE_PENDING = NRC78 = 0x78
subFunctionNotSupportedInActiveSession = NRC7E = '7E'
serviceNotSupportedInActiveSession = NRC7F = '7F'

# UDS message layout
SID_POSITION = 0
SUB_FUNC_POSITION = 1

##############################################################################
#              Bosch CM diagnostic description(cdd)
##############################################################################
# Sessions


# Ecu Reset


# Security Access


# ECU Identification
# DID

# Stored Data


# Routine Control


# Test Present


# Memory


# Upload/Download
