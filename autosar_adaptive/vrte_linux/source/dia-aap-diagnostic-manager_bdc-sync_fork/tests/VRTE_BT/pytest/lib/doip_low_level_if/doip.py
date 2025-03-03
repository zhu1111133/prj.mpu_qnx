########################################################################################################################
# \file    
#
# \brief  taken over from Shrikants 'Garagtest'
#
# \copyright  (c) 2020 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
########################################################################################################################
import struct
import binascii
from . debug import dprint
#from testcases_m import assrt,TR

DOIP_UDP_DISCOVERY_PORT = 13400
DOIP_UDP_DISCOVERY_PORT_2 = 13402  # When working on the same device we can't listen on the same port
DOIP_TCP_PORT = 13400
DOIP_PROTOCOL_VERSION = 0x03  # Table 16 - Doip ISO 13400-2:2019

# Generic doip header negative acknowledge codes
DOIP_HDR_NACK_INCORRECT_PATTERN_FORMAT = 0x00
DOIP_HDR_NACK_UNKNOWN_PAYLOAD_TYPE = 0x01
DOIP_HDR_NACK_MESSAGE_TO_LARGE = 0x02
DOIP_HDR_NACK_OUT_OF_MEMORY = 0x03
DOIP_HDR_NACK_INVALID_PAYLOAD_LENGTH = 0x04

# Diagnostic message negative acknowledge codes
DOIP_MSG_NACK_INVALID_SOURCE_ADDRESS = 0x02
DOIP_MSG_NACK_UNKNOWN_TARGET_ADDRESS = 0x03
DOIP_MSG_NACK_MESSAGE_TOO_LARGE = 0x04
DOIP_MSG_NACK_OUT_OF_MEMORY = 0x05
DOIP_MSG_NACK_TARGET_UNREACHABLE = 0x06
DOIP_MSG_NACK_UNKNOWN_NETWORK = 0x07
DOIP_MSG_NACK_TRANSPORT_PROTOCOL_ERROR = 0x08

DOIP_MSG_ACK_OK=0
DOIP_MSG_ACK_NOK=1
DOIP_MSG_ACK_ERROR=2


class DOIP_PAYLOAD_TYPES:
    GENERIC_DOIP_HEADER = 0x0
    VEHICLE_IDENTIFICATION_REQUEST_GENERAL = 0x1
    VEHICLE_IDENTIFICATION_REQUEST_BY_EID = 0x2
    VEHICLE_IDENTIFICATION_REQUEST_BY_VIN = 0x3
    VEHICLE_ANNOUNCEMENT_IDENTIFICATION_RESPONSE = 0x4
    ROUTING_ACTIVATION_REQUEST = 0x5
    ROUTING_ACTIVATION_RESPONSE = 0x6
    ALIVE_CHECK_REQUEST = 0x7
    ALIVE_CHECK_RESPONSE = 0x8
    # Reserved...
    DOIP_ENTITY_STATUS_REQUEST = 0x4001
    DOIP_ENTITY_STATUS_REPONSE = 0x4002
    DIAGNOSTIC_POWER_MODE_INFO_REQUEST = 0x4003
    DIAGNOSTIC_POWER_MODE_INFO_REPONSE = 0x4004
    # Reserved...
    DIAGNOSTIC_MESSAGE = 0x8001
    DIAGNOSTIC_MESSAGE_ACK = 0x8002
    DIAGNOSTIC_MESSAGE_NACK = 0x8003  # Negative ack
    RESERVED_MANUFACTURER_START = 0xf000
    RESERVED_MANUFACTURER_END = 0xffff

class ROUTING_ACTIVATION_TYPES:
    DEFAULT = 0x00
    WWH_OBD = 0x01
    # Reserved...
    CENTRAL_SECURITY = 0xE0  # OEM specific
    # Additional OEM specific..

class ROUTING_ACTIVATION_RESPONSE_CODE:
    # According to ISO-13400 Table 25
    # 0-6 Error codes
    # 7-F Reserved
    SUCCESSFULLY_ACTIVATED = 0x10
    CONFIRMATION_IS_REQUIRED = 0x11
    # Reserved...

class TIMING_PARAMETERS:
    '''
    According to ISO 13400-2:2019 Table 12
    '''
    A_DOIP_CTRL = 2.0
    A_DOIP_ANNOUNCE_WAIT_MAX = 0.5
    A_DOIP_ANNOUNCE_INTERVAL = 0.5
    A_DOIP_ANNOUNCE_NUM = 3
    A_DOIP_DIAGNOSTIC_MESSAGE = 2.0
    A_DOIP_DIAGNOSTIC_MESSAGE_ECU = 0.05
    T_TCP_GENERAL_INACTIVITY = 300.0
    T_TCP_INITIAL_INACTIVITY = 2.0
    T_TCP_ALIVE_CHECK = 0.5
    A_PROCESSING_TIME = 2.0
    A_VEHICLE_DISCOVERY_TIMER = 5.0


class DoIPException(Exception):
    pass


class DoIPDiagnosticsException(Exception):
    pass


class DoIPRouteActivationException(Exception):
    pass
# Todo: parse message header


class EntityInformation:
    def __init__(self):
        self.ip = []
        self.vin = []
        self.logical_address = []
        self.eid = []
        self.gid = []
        self.further_action = []
        self.sync_status = []

class DoIPMessageResult:
    
    def __init__(self):
        self.ok=False
        self.NRC78_Received=False
        self.validDataAfterTimeout=False
        self.ReceiveTimeout=False
        self.NRC78Cnt=0

class DoIPMessage:
    def __init__(self, data_buffer=None):
        self.protocol = -1
        self.payload_type = -1
        self.payload_length = -1
        self.payload = ''
        self.hex = ''
        self.source_address = -1
        self.target_address = -1
        self.more_data_in_payload=False
        self.more_payload =''
        self.outcome = DoIPMessageResult()
        if data_buffer is not None:
            self.unpack(data_buffer)
            
    def hexMsg(self,msg):
        s=''
        for i in range(0,len(msg),2):
            s+=msg[i:i+2].upper()+' '
            
        return s[:-1]
    
    def unpack(self, buf):
        """ Unpack a message from a buffer """
        try:
            
            self.protocol, inverse_protocol, self.payload_type, self.payload_length = struct.unpack('>BBHI', buf[:8])
            self.payload = buf[8:(8+self.payload_length)]
            self.hex = self.hexMsg(self.payload[4:].hex())
            if self.payload_length < len(buf[8:]):
                self.outcome.ok=True
                
                self.more_data_in_payload=True
                self.more_payload=buf[(8+self.payload_length):]
                #assrt(True,"Response  ------- : %s"%(binascii.hexlify(self.more_payload)))
##                raise DoIPException(
##                    'Failed unpacking DoIPMessage: payload length mismatch %d != %d    %s   %s'%(self.payload_length,
##                                                                                              len(self.payload),self.hex,self.payload))
            elif self.payload_length > len(self.payload):
                  raise DoIPException(
                    'Failed unpacking DoIPMessage: payload length mismatch %d != %d    %s   %s'%(self.payload_length,
                                                                                              len(self.payload),self.hex,self.payload))
            else:
                self.outcome.ok=True
            
        except struct.error:
            raise DoIPException('Failed unpacking DoIPMessage: ' + buf)


class DoIPMessageGenerator:
    
    def __init__(self):
        self._protocol_ver_header = struct.pack('>BB',DOIP_PROTOCOL_VERSION, DOIP_PROTOCOL_VERSION ^ 0xff)

    def pack(self, payload_type, payload=bytes()):
        """ byte array of entire doip message """
        payload_length = len(payload)
        if payload_length > 0xffffffff:
            raise DoIPException('Invalid doip payload length: 0x%X'%(payload_length))

        buf = self._protocol_ver_header
        buf+=struct.pack('>H', payload_type)
        buf+=struct.pack('>I', payload_length)
        buf+=payload
        return buf

    def unpackDiagnosticsPayload(self, msg):
        msg.target_address, msg.source_address = struct.unpack('>HH', msg.payload[:4])
        # Todo: also return buffer?

    def unpack(self, message):
        """ Get the unpacked message. May throw DoIPException on error """
        doip_message = DoIPMessage()
        doip_message.unpack(message)
        return doip_message

    # Vehicle\Doip Entity identification process
    # Here are few basic functions that allow simple identification
    def requestVehicleAnnouncement(self, vin=None, eid=None):
        """
        Creates vehicle identification request.
        message ids: 0x0001, 0x0002, 0x0003
        :return:
        """
        # | UDP
        # ----------------
        # | Type | NA-0 / VIN-17 / EID-6 |
        # ----------------
        if vin is None and eid is None:
            return self.pack(DOIP_PAYLOAD_TYPES.VEHICLE_IDENTIFICATION_REQUEST_GENERAL)
        elif vin is not None:
            return self.pack(DOIP_PAYLOAD_TYPES.VEHICLE_IDENTIFICATION_REQUEST_BY_VIN, vin)
        elif eid is not None:
            return self.pack(DOIP_PAYLOAD_TYPES.VEHICLE_IDENTIFICATION_REQUEST_BY_EID, eid)

    def createVehicleAnnouncement(self):
        """
        Creates vehicle identification message, A response to the vehicle Announcement/Identification message.
        message id: 0x0004
        :return:
        """
        buf = bytearray()
        # TODO: this data should be received and in some class
        my_vin = [0xCC] * 17
        my_logical_address = 0x0DFF
        my_eid = [0x00, 0x01, 0x02, 0x03, 0x04, 0x05]  # MAC address is can be used
        my_gid = [0xdd] * 6
        further_action = 0x10
        sync_status = 0x00
        buf.extend(my_vin)
        buf.extend(struct.pack('>H', my_logical_address))
        buf.extend(my_eid)
        buf.extend(my_gid)
        buf.extend(struct.pack('>B', further_action))
        buf.extend(struct.pack('>B', sync_status))
        return self.pack(DOIP_PAYLOAD_TYPES.VEHICLE_ANNOUNCEMENT_IDENTIFICATION_RESPONSE, buf)

    def handleVehicleAnnouncement(self, msg, address):
        """
        Handles a message identification message
        Update/Add the data to the connection list
        :return:
        """
        entity_info = EntityInformation()
        entity_info.ip = address[0]
        entity_info.vin = [ord(b) for b in msg.payload[:17]]
        entity_info.logical_address = struct.unpack('>H', msg.payload[17:19])
        entity_info.eid = [ord(b) for b in msg.payload[19:25]]
        entity_info.gid = [ord(b) for b in msg.payload[25:31]]
        entity_info.further_action = struct.unpack('>B', msg.payload[31])
        entity_info.sync_status = struct.unpack('>B', msg.payload[32])

        return entity_info

    def createDiagnosticsPayload(self, source_address, target_address, diagnostics_data):
        """
        :param source_address:
        :param target_address:
        :param diagnostics_data: the diagnostics message itself (UDS - ISO 27145-3 )
        :return: the payload buffer to be sent over the transport layer (TCP/UDP)
        """
        buf = struct.pack('>H', source_address)
        buf+=struct.pack('>H', target_address)
        buf+=diagnostics_data
        return buf

    def createAck(self):
        pass

    def createNAck(self):
        pass

    def createDiagnostictsAck(self, source_address, target_address, message_id, ack_code,data):
        buf = struct.pack('>BB',DOIP_PROTOCOL_VERSION, DOIP_PROTOCOL_VERSION ^ 0xff)
        buf+=struct.pack('>H', message_id)
        buf+=struct.pack('>I', 5)
        buf+=struct.pack('>H', target_address)
        buf+=struct.pack('>H', source_address)
        buf+=struct.pack('>B', ack_code)
        buf+=data
        return buf

    def analyzeDiagnosticsAck(self, msg_buffer):
        msg = DoIPMessage()
        try:
            msg.unpack(msg_buffer)
            if msg.payload_length < 5:  # Todo: Change ACK_LENGTH to const
                return DOIP_MSG_ACK_NOK, DOIP_MSG_NACK_OUT_OF_MEMORY, msg
            msg.target_address, msg.source_address, ack_code = struct.unpack('>HHB', msg.payload[:5])
            if msg.payload_type == DOIP_PAYLOAD_TYPES.DIAGNOSTIC_MESSAGE_ACK:
                return DOIP_MSG_ACK_OK, ack_code,msg
            if msg.payload_type == DOIP_PAYLOAD_TYPES.DIAGNOSTIC_MESSAGE_NACK:
                #Todo: do we want a better handling for NACK?
                return DOIP_MSG_ACK_NOK, ack_code,msg
        except:
            return DOIP_MSG_ACK_ERROR, None,msg
            #Todo: Error handling
            #raise
        return DOIP_MSG_ACK_ERROR, None,msg

    def performDiagnostics(self, diag_data=[], source_address=0, target_address=0):
        """
        Performs a diagnostics request, the data should be received according to request
        Payload type - 0x8001
        :param diag_data: diagnostics message to be send
        :return: the message to be send to doip destination for diagnostics
        """

        payload = self.createDiagnosticsPayload(source_address=source_address,
                                                target_address=target_address,
                                                diagnostics_data=diag_data)

        msg = self.pack(payload_type=DOIP_PAYLOAD_TYPES.DIAGNOSTIC_MESSAGE,
                        payload=payload)
        return msg

    def handleDiagnosticts(self, msg, sock):
        # Todo: more verification
        if msg.payload_type != DOIP_PAYLOAD_TYPES.DIAGNOSTIC_MESSAGE:
            raise DoIPDiagnosticsException("Bad Payload type %d"%(msg.payload_type))
        self.unpackDiagnosticsPayload(msg)
        #createDiagnostictsAck(self, source_address, target_address, message_id, ack_code,data):
        ack_buffer = self.createDiagnostictsAck(msg.source_address, msg.target_address,DOIP_PAYLOAD_TYPES.DIAGNOSTIC_MESSAGE_ACK, 0, "2")
        sock.send(ack_buffer)
        dprint("Response : %s"%(binascii.hexlify(ack_buffer)),'DEBUG')
        # Todo: msg.payload to msg.target_address
        return ack_buffer

    def requestRouteActivation(self, source_address, activation_type=ROUTING_ACTIVATION_TYPES.DEFAULT,rsvMfData=None):
        buf = struct.pack('>H', source_address)
        buf+=struct.pack('>B', activation_type)
        buf+=struct.pack('>I', 0x00000000)  # Reserved
        if(rsvMfData!=None):
            buf+=struct.pack('>I', rsvMfData)  # Reserved
        #buf+=struct.pack('>B', 0x00)
        #buf.extend(struct.pack('>I', -))  # Reserved for OEM specific use!
        return self.pack(payload_type=DOIP_PAYLOAD_TYPES.ROUTING_ACTIVATION_REQUEST, payload=buf)

    def handleRouteActivationRequest(self, msg):
        source_address, activation_type = struct.unpack(">HB", msg.payload[:3])
        return source_address, activation_type  # source_address = test equipment
        # Todo: send ack?

    def responseRouteActivation(self, external_equipment_logical_address, entity_logical_address, sock):
        buf = ''#bytearray()
        buf+=struct.pack('>H', external_equipment_logical_address)
        buf+=struct.pack('>H', entity_logical_address)
        # Todo: there is much more logic to implement according to ISO-13400, Figure 9
        buf+=struct.pack('>B', ROUTING_ACTIVATION_RESPONSE_CODE.SUCCESSFULLY_ACTIVATED)
        buf+=struct.pack('>I', 0x00000000)  # Reserved
        msg_buffer = self.pack(payload_type=DOIP_PAYLOAD_TYPES.ROUTING_ACTIVATION_RESPONSE, payload=buf)
#        for i in msg_buffer:
#            print '%02x'%i,
        sock.send(msg_buffer)
        dprint("Response : %s"%(binascii.hexlify(msg_buffer)),'DEBUG')
        #buf.extend(struct.pack('>I', -))  # Reserved for OEM specific use!

    def parseRouteActivationResponse(self, msg):
        # print("parseRouteActivationResponse: payload = {0}".format(msg.payload.hex()))
        response_code="TOO Short Msg"
        if(msg!=None and len(msg.payload)>=7):
            external_equipment_logical_address, entity_logical_address, response_code, reserved_data, oem_data = struct.unpack(">HHBII", msg.payload[:13])

        if response_code is not ROUTING_ACTIVATION_RESPONSE_CODE.SUCCESSFULLY_ACTIVATED:
            #raise(DoIPRouteActivationException('unexpected response code received: %s'%(response_code)))
            return None,None
        return external_equipment_logical_address, entity_logical_address, oem_data

