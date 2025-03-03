"""
Common util functions for Send/Receive/Verify scapy someip messages.
"""

# Common network settings for radar/fusion
from gettext import find
from typing import Dict
import network_settings
import network_settings.multiple_machines
from .cpu_load_utils import *
import paramiko
from scapy.all import *
from enum import Enum
from hashlib import sha256
import time
import copy
from logging import Logger

logger = Logger(__file__)
TP_SEPARATION_TIME = 0.02

class protocol_type(Enum):
    UDP = 0
    TCP = 1
    UDP_TCP = 2
    TP_UDP = 3
    TP_TCP = 4

class source(Enum):
    RADAR = 0
    FUSION = 1

class someip_msg_info:

    def __init__(self, m_id, c_id, s_id, t, p):
        self.message_id = m_id
        self.client_id = c_id
        self.session_id = s_id
        self.type = t
        self.payload = p

class Defragment:

    def __init__(self):
        """
        Initialize class members
        """
        self.payload = bytearray()
        self.bytes_read = 0
        self.offsets = dict()
        self.full_payload_size = 0
        self.is_complete = False
        self.full_tp_message = SOMEIP()
        self.session_id = 0
        self.srv_id = 0
        self.method_id = 0
        self.client_id = 0
        self.proto_ver = 0
        self.iface_ver = 0
        self.retcode = 0
        self.msg_type = 0
        self.frag_size = 0

    def check_fragment(self, fragment):
        """
        Check if current fragment is part of current assembled message
        """
        if fragment.session_id == self.session_id and \
           fragment.srv_id == self.srv_id         and \
           fragment.method_id == self.method_id   and \
           fragment.client_id == self.client_id   and \
           fragment.proto_ver == self.proto_ver   and \
           fragment.iface_ver == self.iface_ver   and \
           fragment.retcode == self.retcode       and \
           fragment.msg_type == self.msg_type:
            ret = True
        else:
            print("Fragment info not matching!")
            ret = False
        if fragment.more_seg == 1 and len(fragment.load) != self.frag_size:
            print("Fragment size not matching!")
            ret = False
        if fragment.offset * 16 < self.bytes_read:
            print("Fragment is not in ascending order!")
            ret = False

        return ret

    def init_tp_info(self, fragment):
        """
        Initialize current TP message info
        """
        self.session_id = fragment.session_id
        self.srv_id = fragment.srv_id
        self.method_id = fragment.method_id
        self.client_id = fragment.client_id
        self.proto_ver = fragment.proto_ver
        self.iface_ver = fragment.iface_ver
        self.retcode = fragment.retcode
        self.msg_type = fragment.msg_type
        self.frag_size = len(fragment.load)

    def defragment(self, fragment):
        """
        Concatenate the complete payload.
        """

        # offset size is shifted by 4 bits at fragmentation
        curr_offset = fragment.offset * 16
        curr_payload_len = len(fragment.load)
        
        if self.bytes_read == 0:
            self.init_tp_info(fragment)
        elif not self.check_fragment(fragment):
            print("Fragment is different, considered new TP message and reset!")
            self.__init__()

        #if msg type is TP type
        if fragment.msg_type in [0x20, 0x21, 0x22, 0xa0, 0xa1] and curr_offset not in self.offsets.keys():
            self.offsets[curr_offset] = curr_payload_len
            if fragment.more_seg == 1:
                self.payload[curr_offset:curr_offset + curr_payload_len] = fragment.load
            elif fragment.more_seg == 0:
                self.payload[curr_offset:curr_offset + curr_payload_len] = fragment.load
                self.full_payload_size = curr_offset + curr_payload_len
                self.full_tp_message = fragment.copy()
                self.full_tp_message.load = None
                self.full_tp_message.offset = 0
                self.full_tp_message.len = 8 #only header part
            else:
                print("Fragment NOK, wrong more_seg value: " + str(fragment.more_seg))
            self.bytes_read += curr_payload_len
        else:
            print("Fragment NOK, wrong type or duplicate, skipping!")

        if self.bytes_read == self.full_payload_size:
            #check if msg is complete
            dictionary_items = self.offsets.items()
            sorted_items = sorted(dictionary_items)
            size_iter = 0
            self.is_complete = True
            #check that all received offsets and payloads make a continous message
            for pair in sorted_items:
                if size_iter != pair[0]:
                    self.is_complete = False
                    print("Created message is NOK!")
                size_iter = pair[0] + pair[1]
            if self.is_complete:
                self.full_tp_message.load = self.payload[0:self.bytes_read]
                self.full_tp_message.len = self.bytes_read + 8 #payload size + header part 8 bytes

class CPULoadClient():
    def __init__(self, hostname, username, password):
        self.username = username
        self.password = password
        self.hostname = hostname
        self.ssh_client = paramiko.SSHClient()
        self._connect()
        self.cpu_load = CPULoad(self.ssh_client) # CPU Load object
    
    def _connect(self):
        self.ssh_client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
        self.ssh_client.connect(hostname=self.hostname,
                                username=self.username,
                                password=self.password)
        logger.info(f'Connected on {self.hostname}; username: {self.username}; password: {self.password}')

def status_request(inParam, settings, sock, address):
    m_id = 0x0fc8 # Helper
    c_id = 0xa00
    payload = bytearray([0x00,0x00,0x00,0x04]) + inParam.to_bytes(4, 'big')
    data = create_message(someip_msg_info(m_id, c_id, settings.session_id, "REQUEST", payload))
    data.srv_id = 0x0064
    send_command(data, settings, sock, address)    
    if sock != None:
        r = get_message(sock, protocol_type.UDP)
        outParam = int.from_bytes(r.payload, "big")
        return outParam
    else:
        return 0

def get_message_expect_id(sock, protocol, t, expected_id, settings, count_wrong_events = 5, timeout = 15.0):
    """
    Receive event notification, skipping other than id.
    """
    no=0
    try:
        while no < count_wrong_events:
            someip = get_message(sock, protocol, timeout)
            if t in [0x02, 0x22]:
                if someip.event_id == expected_id:
                    break
            else:
                if someip.method_id == expected_id:
                    break
            settings.session_id += 1
            no += 1
    except:
        print("The expected event did not arrive")
        return None    
    return someip

def send_command(data, settings, sock, address):
    response = bytes(data)
    settings.session_id += 1
    sock.sendto(response, address)


#
#   Receive
#
def get_message_raw(sock, protocol, timeout = 15.0):
    """
    Receive event notification.
    """
    start_time = time.monotonic()
    sock.settimeout(timeout)
    if protocol is protocol_type.UDP:
        raw_response = sock.recv(network_settings.MAX_UDP_SIZE)
    elif protocol is protocol_type.TCP:
        someip_header = sock.recv(network_settings.SOMEIP_HEADER)
        length = int.from_bytes(someip_header[4:8], "big")
        assert (length >= 8)
        data_length = length - 8
        if (data_length > 0):
            someip_data = b''
            left_time = timeout - (time.monotonic() - start_time)
            while len(someip_data) < data_length and left_time > 0:
                sock.settimeout(left_time)
                someip_data += sock.recv(data_length)
                left_time = timeout - (time.monotonic() - start_time)
            raw_response = someip_header + someip_data
        else:
            raw_response = someip_header
    elif protocol is protocol_type.TP_UDP:
        m_defrag = Defragment()
        try:
            while True:
                fragment = sock.recv(network_settings.MAX_UDP_SIZE)
                if not fragment:
                    break
                someip_frg = SOMEIP(fragment)
                m_defrag.defragment(someip_frg)
                if m_defrag.is_complete:
                    break
            return m_defrag.full_tp_message
        except:
            print("Socket exception, the full TP message was not received...")
            return None
    elif protocol is protocol_type.TP_TCP:
        print("Not yet defined...")
    else:
        print("Error: Invalid protocol type: " + str(protocol))
    return raw_response


def get_message(sock, protocol, timeout = 15.0):
    """
    Receive SOMEIP message.
    """
    raw_response = get_message_raw(sock, protocol, timeout)
    someip = SOMEIP(raw_response)
    return someip


def get_message_from_raw(raw_response):
    """
    Receive SOMEIP message.
    """
    someip = SOMEIP(raw_response)
    return someip


def get_message_expect_events(sock, protocol, expected_ids: Set[int], settings, timeout = 15.0):
    """
    Receive expected events (not eventgroups).
    """
    received_events: Set[int] = set()
    while received_events < expected_ids:
        someip = get_message(sock, protocol, timeout)
        received_events.add(someip.event_id)
    assert received_events == expected_ids


def convert_message(recv_data):
    """
    Convert receive data to someip data
    """
    someip = SOMEIP(recv_data)
    return someip

def verify_udp_ip_address(data, ip_address) :
    """
    Test the actual IP address of data
    """
    assert data[1][0] == ip_address          # before use this method, listen on sock with " data = settings.sd_sock.recvfrom(network_settings.MAX_UDP_SIZE)"

def get_sd(sock, timeout = 0):
    """
    Receive multicast message.
    """
    if (timeout > 0):
        sock.settimeout(timeout)
    raw_response = sock.recv(network_settings.MAX_UDP_SIZE)
    return raw_response

def get_sd_ignore_type(sock, typeList, timeout = 10):
    """
    Receive multicast message, skipping others in the typeList.
    """
    sock.settimeout(timeout)
    okType = False
    while not okType:
        raw_response = sock.recv(network_settings.MAX_UDP_SIZE)
        sd = SD(raw_response[len(SOMEIP()):len(raw_response)])
        if (sd.entry_array[0].type not in typeList):
            okType = True
    print("Get SD")
    someip = SOMEIP(raw_response[0:len(SOMEIP())])
    print(repr(someip))
    print(repr(sd))
    return raw_response

def get_sd_message_raw(sock, timeout = 5):
    """
    Receive multicast message, skipping others in the typeList.
    """
    sock.settimeout(timeout)
    raw_response = sock.recv(network_settings.MAX_UDP_SIZE)
    return raw_response

#
#   Send
#
def send_findservice(protocol, settings, sock, wildcard = False, major_ver = 0x1, minor_ver = 0x00000000, unicast_flag = 0x01):
    """
    Send FindService.
    """
    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    #sip.session_id = 1
    if 'sd_session_id' in dir(settings):
        settings.sd_session_id += 1
        sip.session_id = settings.sd_session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    ea = SDEntry_Service()
    ea.type = 0x00 #Find
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_2=0x0
    ea.srv_id = 0x0063
    if wildcard:
        ea.inst_id = 0xffff
        ea.major_ver = 0xff
        ea.ttl = 0xffffff
        ea.minor_ver = 0xffffffff
    else:
        ea.inst_id = 0x0013
        ea.major_ver = major_ver
        ea.ttl = 30
        ea.minor_ver = minor_ver

    sd = SD()

    oa = SDOption_IP4_EndPoint()
    oa.addr = network_settings.RADAR_IP
    if (protocol == protocol_type.UDP):
        oa.l4_proto = 17    #UDP
        oa.port = network_settings.UDP_RADAR_PORT
        ea.n_opt_1=0x1
        sd.set_optionArray(oa)
    elif (protocol == protocol_type.TCP):
        oa.l4_proto = 6     #TCP
        oa.port = network_settings.TCP_RADAR_PORT
        ea.n_opt_1=0x1
        sd.set_optionArray(oa)
    else:
        oa.l4_proto == 17
        oa.port = network_settings.UDP_RADAR_PORT
        oa2 = SDOption_IP4_EndPoint()
        oa2.addr = network_settings.RADAR_IP
        oa2.l4_proto = 6     #TCP
        oa2.port = network_settings.TCP_RADAR_PORT
        ea.n_opt_1=0x2
        sd.set_optionArray([oa,oa2])

    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", unicast_flag)
    sd.set_entryArray(ea)

    find = sip/sd

    print('\nSending find service...')
    message = bytes(find)
    sock.sendto(message,(network_settings.MULTICAST_GROUP,network_settings.SD_PORT))


def send_offerservice(protocol, settings, sock, ttl = 30, type = 0x01, session_id = None, major_ver = 1, minor_ver = 0, srv_id = 0xffff, inst_id=0x0013):
    """
    Send OfferService.
    """

    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = srv_id
    sip.method_id = 0x8100
    sip.client_id = 0x0
    if session_id != None :
        sip.session_id = session_id
        session_id +=1
    if 'sd_session_id' in dir(settings):
        settings.sd_session_id += 1
        sip.session_id = settings.sd_session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    ea = SDEntry_Service()
    ea.type = type
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_2=0x0
    ea.srv_id = 0x0063
    ea.inst_id = inst_id
    ea.major_ver = major_ver
    ea.ttl = ttl
    ea.minor_ver = minor_ver

    sd = SD()

    oa = SDOption_IP4_EndPoint()
    oa.addr = network_settings.RADAR_IP
    if (protocol == protocol_type.UDP):
        oa.l4_proto = 17    #UDP
        oa.port = network_settings.UDP_RADAR_PORT
        ea.n_opt_1=0x1
        sd.set_optionArray(oa)
    elif (protocol == protocol_type.TCP):
        oa.l4_proto = 6     #TCP
        oa.port = network_settings.TCP_RADAR_PORT
        ea.n_opt_1=0x1
        sd.set_optionArray(oa)
    else:
        oa.l4_proto == 17
        oa.port = network_settings.UDP_RADAR_PORT
        oa2 = SDOption_IP4_EndPoint()
        oa2.addr = network_settings.RADAR_IP
        oa2.l4_proto = 6     #TCP
        oa2.port = network_settings.TCP_RADAR_PORT
        ea.n_opt_1=0x2
        sd.set_optionArray([oa,oa2])

    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.set_entryArray(ea)

    offer = sip/sd

    print('\nSending offer service...')
    message = bytes(offer)
    sock.sendto(message,(network_settings.MULTICAST_GROUP,network_settings.SD_PORT))
    if session_id != None :
        return session_id
        
def send_subscribe(eventGroup, ttl, protocol, settings, sock, srv_id=0x0063, session_id = None, major_ver=0x01, reqInit = True):
    """
    Send Subscribe/ Unsubscribe (ttl = 0).
    """

    settings.session_id += 1
    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    if session_id == None :
        sip.session_id = settings.session_id
    else :
        sip.session_id = session_id
        session_id += 1
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    # Subscribe
    ea = SDEntry_EventGroup()
    ea.type = 0x06 #Subscribe
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_2=0x0
    ea.srv_id = srv_id
    ea.inst_id = 0x0013
    ea.major_ver = major_ver
    ea.ttl = ttl
    ea.res = 0
    ea.cnt = 1
    ea.eventgroup_id = eventGroup

    oa = SDOption_IP4_EndPoint()
    oa.type = 4 #IP4 Endpoint
    oa.addr = network_settings.FUSION_IP
    sd = SD()
    if (protocol == protocol_type.UDP):
        oa.l4_proto = 17    #UDP
        oa.port = network_settings.UDP_FUSION_PORT
        ea.n_opt_1=0x1
        sd.set_optionArray(oa)
    elif (protocol == protocol_type.TCP):
        oa.l4_proto = 6     #TCP
        oa.port = network_settings.TCP_FUSION_PORT
        ea.n_opt_1=0x1
        sd.set_optionArray(oa)
    else:
        oa.l4_proto == 17
        oa.port = network_settings.UDP_FUSION_PORT
        oa2 = SDOption_IP4_EndPoint()
        oa2.addr = network_settings.FUSION_IP
        oa2.l4_proto = 6     #TCP
        oa2.port = network_settings.TCP_FUSION_PORT
        ea.n_opt_1=0x2
        sd.set_optionArray([oa,oa2])
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)

    # stop Subscribe
    ea2 = SDEntry_EventGroup()
    ea2 = copy.copy(ea)
    ea2.ttl = 0

    if (reqInit and (ttl > 0)):
        sd.set_entryArray([ea2,ea])
    else:
        sd.set_entryArray(ea)

    subscribe = sip/sd

    print('\nSending subscribe service...')
    message = bytes(subscribe)
    sock.sendto(message,(network_settings.RADAR_IP,network_settings.SD_PORT))
    if session_id != None :
        return session_id

def send_subscribeAck(eventGroup, settings, sock, ttl = 23, dst_ip = network_settings.FUSION_IP, major_ver = 1, session_id = None):
    """
    Send SubscribeAck.
    """

    settings.session_id += 1
    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    if session_id != None :
        sip.session_id = session_id
        session_id += 1
    else :
        sip.session_id = settings.session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    ea = SDEntry_EventGroup()
    ea.type = 0x07 #Subscribe Ack
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_1=0x0
    ea.n_opt_2=0x0
    ea.srv_id = 0x0063
    ea.inst_id = 0x0013
    ea.major_ver = major_ver
    ea.ttl = ttl
    ea.res = 0
    ea.cnt = 1
    ea.eventgroup_id = eventGroup

    sd = SD()
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.set_entryArray(ea)

    subscribeAck = sip/sd

    print('\nSending subscribe Ack...')
    message = bytes(subscribeAck)
    sock.sendto(message,(dst_ip, network_settings.SD_PORT))
    if session_id != None :
        return session_id

def create_message(msg_info, retcode="E_OK", srv_id=0x0063, fragsize=1392, iface_ver=1):
    """
    Send method response.
    """
    msgLen = 0
    if msg_info.payload is not None:
        msgLen = len(msg_info.payload)

    sip = SOMEIP()
    sip.srv_id = srv_id                         #Message ID: Service ID
    if msg_info.type in ("NOTIFICATION", 0x22):
        sip.sub_id = "EVENT_ID"
        sip.event_id = msg_info.message_id      #Message ID: Event ID
    else:
        sip.sub_id = "METHOD_ID"
        sip.method_id = msg_info.message_id     #Message ID: Method ID

    sip.len = 8 + msgLen                        #Length (of the below)
    sip.client_id = msg_info.client_id          #Request ID: Client ID
    sip.session_id = msg_info.session_id        #Request ID: Session ID
    sip.proto_ver = 1                           #Protocol Version
    sip.iface_ver = iface_ver                   #Interface Version
    sip.msg_type = msg_info.type                #Message Type
    sip.retcode = retcode                       #Return Code

    if msg_info.payload is not None:
        sip.add_payload(msg_info.payload)
        if msg_info.type in [0x20, 0x21, 0x22, 0xa0, 0xa1]:
            sip_frags = sip.fragment(fragsize)
            return sip_frags

    return sip

def create_s2s_message(msg_info, srv_id=0x0063):
    """
    Send method response.

    """
    msgLen = 0
    if msg_info.payload is not None:
        msgLen = len(msg_info.payload)
    
    s2s_message= srv_id.to_bytes(2, 'big') + msg_info.message_id.to_bytes(2, 'big') + msgLen.to_bytes(4, 'big')

    for i in range(msgLen):
        s2s_message= s2s_message + msg_info.payload[i].to_bytes(1, 'big')

    return s2s_message

def send_message(data, protocol, settings, sock):
    if protocol is protocol_type.TCP:
        message = bytes(data)
        sock.sendall(message)
    elif protocol is protocol_type.UDP:
        if (settings.msg_source == source.RADAR):
            message = bytes(data)
            sock.sendto(message,(network_settings.FUSION_IP,network_settings.UDP_FUSION_PORT))
        else:
            message = bytes(data)
            sock.sendto(message,(network_settings.RADAR_IP,network_settings.UDP_RADAR_PORT))
    elif protocol is protocol_type.TP_UDP:
        if (settings.msg_source == source.RADAR):
            for frag in data:
                message = bytes(frag)
                time.sleep(TP_SEPARATION_TIME)
                sock.sendto(message,(network_settings.FUSION_IP,network_settings.UDP_FUSION_PORT))
        else:
            for frag in data:
                message = bytes(frag)
                sock.sendto(message,(network_settings.RADAR_IP,network_settings.UDP_RADAR_PORT))
    elif protocol is protocol_type.TP_TCP:
        print("Not yet implemented...")
    else:
        print("Error: Invalid protocol type: " + str(protocol))
    settings.session_id += 1

def send_TP_fragment(frag, settings, sock):
    if settings.msg_source == source.RADAR:
        message = bytes(frag)
        time.sleep(0.01)
        sock.sendto(message,(network_settings.FUSION_IP,network_settings.UDP_FUSION_PORT))
    else:
        message = bytes(frag)
        sock.sendto(message,(network_settings.RADAR_IP,network_settings.UDP_RADAR_PORT))
    
    settings.next_someip_id += 1

#
#   Verify
#
def verify_offer(offer_data, protocol, ttl=0x0a, srv_id = 0x63, inst_id = 0x13, major_ver=0x01, minor_ver=0x0, session_id = None, radar_ip=network_settings.RADAR_IP, port=network_settings.UDP_RADAR_PORT, portTcp=network_settings.TCP_RADAR_PORT):
    """
    Verify offer.
    """
    someip = SOMEIP(offer_data[0:len(SOMEIP())])
    sd = SD(offer_data[len(SOMEIP()):len(offer_data)])
    METHOD_ID_START_BYTE = 2
    METHOD_ID_END_BYTE = 3
    LENGTH_OF_ENTRIES_ARRAY_START_BYTE = 20
    LENGTH_OF_ENTRIES_ARRAY_END_BYTE = 23
    LENGTH_OF_OPTIONS_ARRAY_START_BYTE = 40
    LENGTH_OF_OPTIONS_ARRAY_END_BYTE = 43
    assert someip.srv_id == 0xffff
    assert someip.client_id == 0x0000 # TBC: "PRS_SOMEIPSD_00155": should include Client ID Prefix, in our case last byte of IPv4 address
    assert someip.proto_ver == 0x01
    assert someip.iface_ver == 0x01
    assert someip.msg_type  == 0x02
    method_id = int.from_bytes(offer_data[METHOD_ID_START_BYTE:METHOD_ID_END_BYTE + 1], 'big')
    assert method_id == 0x8100                      #Method ID
    length_of_entries_array = int.from_bytes(offer_data[LENGTH_OF_ENTRIES_ARRAY_START_BYTE:LENGTH_OF_ENTRIES_ARRAY_END_BYTE + 1], 'big')
    assert length_of_entries_array == 16            #Length of entries array (a single instance discovered)
    assert sd.flags == 0xc0                         #Reboot and Unicast flags set.
    assert sd.get_flag('REBOOT') == 0x01
    assert sd.get_flag('UNICAST') == 0x01
    assert sd.entry_array[0].type == 0x01           #Offer Service
    assert sd.entry_array[0].index_1 == 0x0         #Index1
    assert sd.entry_array[0].index_2 == 0x0         #Index2
    if (protocol == protocol_type.UDP_TCP):
        assert sd.entry_array[0].n_opt_1 == 0x2     #
    else:
        assert sd.entry_array[0].n_opt_1 == 0x1     #
    assert sd.entry_array[0].n_opt_2 == 0x0         #
    assert sd.entry_array[0].srv_id == srv_id       #Service ID
    assert sd.entry_array[0].inst_id == inst_id     #Instance ID
    assert sd.entry_array[0].major_ver == major_ver #Major Version
    assert sd.entry_array[0].ttl == ttl             #TTL
    assert sd.entry_array[0].minor_ver == minor_ver #Minor Version
    length_of_options_array = int.from_bytes(offer_data[LENGTH_OF_OPTIONS_ARRAY_START_BYTE:LENGTH_OF_OPTIONS_ARRAY_END_BYTE + 1], 'big')
    if (protocol == protocol_type.UDP_TCP):
        assert length_of_options_array == 24            #Length of options array
        #assert sd.option_array[0].length == 9
        assert sd.option_array[0].type == 0x04          #IPv4
        assert sd.option_array[0].addr == radar_ip
        assert sd.option_array[0].l4_proto == 17        #UDP
        assert sd.option_array[0].port == port
        assert sd.option_array[1].type == 0x04          #IPv4
        assert sd.option_array[1].addr == radar_ip
        assert sd.option_array[1].l4_proto == 6         #TCP
        assert sd.option_array[1].port == portTcp  
    else:
        assert length_of_options_array == 12            #Length of options array (the single instance's options info)
        #assert sd.option_array[0].length == 9
        assert sd.option_array[0].type == 0x04          #IPv4
        assert sd.option_array[0].addr == radar_ip
        if (protocol == protocol_type.TCP):
            assert sd.option_array[0].l4_proto == 6     #TCP
            assert sd.option_array[0].port == portTcp
        else:
            assert sd.option_array[0].l4_proto == 17    #UDP
            assert sd.option_array[0].port == port
    verify_sd_serialization(offer_data)
    if session_id != None :
        assert someip.session_id == session_id
        session_id += 1
        return session_id 

def verify_sd_serialization(data, entries = 1):
    sd_length = int.from_bytes(data[4 : 4 + 4], "big", signed=False)
    assert sd_length == len(data) - 8   # length 4 bytes (remaining bytes in SD)
    c_id = int.from_bytes(data[8 : 8 + 2], "big", signed=False)
    assert c_id == 0x0000                   # client ID 2 bytes (shall be 0x0000)
    s_id = int.from_bytes(data[8 + 2 : 8 + 4], "big", signed=False)
    assert data[12] == 0x01                 # protocol version 1 byte (0x01)
    assert data[12 + 1] == 0x01             # interface version 1 byte (0x01)
    assert data[12 + 2] == 0x02             # message type 1 byte (0x02)
    assert data[12 + 3] == 0x00             # return code 1 byte (0x00)
    assert data[12 + 4] == 0xc0             # Flags in SOME/IP-SD Header(Reboot and Unicast)
    for i in range(3):
        assert data[12 + 5 + i] == 0x00     # reserved field 3 bytes
    for i in range(3):
        assert data[12 + 8 + i] == 0x00     # length of entries array
    assert data[12 + 11] == entries * 0x10  # last byte of entries array

def verify_s2s_message(s2s, msg_info):
    """
    Verify received message
    """
    s2s_srv_id = int.from_bytes(s2s[0:2], byteorder='big', signed=False)
    s2s_event_id = int.from_bytes(s2s[2:4], byteorder='big', signed=False)
    s2s_len = int.from_bytes(s2s[4:8], byteorder='big', signed=False)
    assert (s2s_srv_id == 0x63)                         #Message ID: Service ID
    assert (s2s_event_id == msg_info.message_id)        #Message ID: Event ID
    msgLen = 0
    if msg_info.payload is not None:
        msgLen = len(msg_info.payload)
    assert (s2s_len == msgLen)                          #Length (of the below)
    if msg_info.payload is not None:
        assert s2s[8:(8+msgLen)] == msg_info.payload    #Payload 

def verify_message(someip, msg_info, srv_id=0x0063, iface_ver=0x01):
    """
    Verify received message
    """
    msgLen = 0
    if msg_info.payload is not None:
        msgLen = len(msg_info.payload)
    assert someip.srv_id == srv_id                      #Message ID: Service ID
    if msg_info.type in [0x02, 0x22]:
        assert someip.event_id == msg_info.message_id   #Message ID: Event ID
    else:
        assert someip.method_id == msg_info.message_id  #Message ID: Method ID
    assert someip.len == 8 + msgLen                     #Length (of the below)
    assert someip.client_id == msg_info.client_id       #Request ID: Client ID
    # if (msg_info.session_id != 0):
    #     assert someip.session_id == msg_info.session_id  # TO DO
    assert someip.proto_ver == 0x01                     #Protocol Version
    assert someip.iface_ver == iface_ver                #Interface Version
    assert someip.msg_type == msg_info.type             #Message Type
    assert someip.retcode == 0x00                       #Return Code
    if msg_info.payload is not None:
        if someip.len <= 123000:
            if len(msg_info.payload) > 0:
                assert someip.load == msg_info.payload      #Payload
            else:
                try:
                    payload = someip.load
                    assert payload == msg_info.payload
                except AttributeError:
                    print('INFO: No payload in someip packet')
        else:
            #in case of very large payload direct assertion doesn't work on QNX
            #we will use the hash of the 2 payloads to check if equal
            h1=sha256()
            h1.update(someip.load)
            h2=sha256()
            h2.update(msg_info.payload)
            assert h1.hexdigest() == h2.hexdigest()
    else:
        assert hasattr(someip, 'load') == False

def verify_find(find_data, wildcard = False, inst_id = 0x13, srv_id = 0x63, ttl = 0x0a, major_ver = 0x01, minor_ver = 0x00000000, session_id = None):
    """
    Verify multicast response.
    """
    someip = SOMEIP(find_data[0:len(SOMEIP())])
    sd = SD(find_data[len(SOMEIP()):len(find_data)])
    METHOD_ID_START_BYTE = 2
    METHOD_ID_END_BYTE = 3
    LENGTH_OF_ENTRIES_ARRAY_START_BYTE = 20
    LENGTH_OF_ENTRIES_ARRAY_END_BYTE = 23
    
    if not sd.option_array:
        for option in sd.option_array:
            assert option.type != 0x04 # IPv4 Endpoint Option
            assert option.type != 0x06 # IPv6 Endpoint Option
            assert option.type != 0x14 # IPv4 Multicast Option
            assert option.type != 0x16 # IPv6 Multicast Option
        
    assert someip.srv_id == 0xffff
    assert someip.client_id == 0x0000 # TBC: "PRS_SOMEIPSD_00155": should include Client ID Prefix, in our case last byte of IPv4 address
    assert someip.proto_ver == 0x01
    assert someip.iface_ver == 0x01
    assert someip.msg_type  == 0x02
    method_id = int.from_bytes(find_data[METHOD_ID_START_BYTE:METHOD_ID_END_BYTE + 1], 'big')
    assert method_id == 0x8100                    #Method ID
    length_of_entries_array = int.from_bytes(find_data[LENGTH_OF_ENTRIES_ARRAY_START_BYTE:LENGTH_OF_ENTRIES_ARRAY_END_BYTE + 1], 'big')
    assert length_of_entries_array == 16          #Length of entries array (a single instance discovered)
    assert sd.flags == 0xc0                       #Reboot and Unicast flags set.
    assert sd.get_flag('REBOOT') == 0x01
    assert sd.get_flag('UNICAST') == 0x01
    assert sd.entry_array[0].type == 0x00         #Find Service
    assert sd.entry_array[0].index_1 == 0x0       #Index1
    assert sd.entry_array[0].index_2 == 0x0       #Index2
    assert sd.entry_array[0].n_opt_1 == 0x0       #
    assert sd.entry_array[0].n_opt_2 == 0x0       #
    assert sd.entry_array[0].srv_id == srv_id     #Service ID
    assert sd.entry_array[0].ttl == ttl           #TTL

    if wildcard:
        assert sd.entry_array[0].inst_id == 0xffff          #Instance ID
        #assert sd.entry_array[0].major_ver == 0xff          #Major Version
        assert sd.entry_array[0].minor_ver == 0xffffffff    #Minor Version
    else:
        assert sd.entry_array[0].inst_id == inst_id         #Instance ID
        assert sd.entry_array[0].major_ver == major_ver     #Major Version
        assert sd.entry_array[0].minor_ver == minor_ver     #Minor Version

    verify_sd_serialization(find_data)
    if session_id != None :
        assert someip.session_id == session_id
        session_id += 1
        return session_id 

def get_event_group(sd_data)->int:
    """
    Return the eventgroup from a subscription request.
    """
    try:
        sd = SD(sd_data[len(SOMEIP()):len(sd_data)])
        event_group_id = sd.entry_array[0].eventgroup_id
    except (ValueError, AttributeError):
        print('Not a subscribe SD packet...')
        print(repr(sd_data))
        return -1
    return event_group_id


def verify_subscribe(data, eventGroup, protocol, settings, major_ver=0x01, session_id = None, reqInit = True, ttl = 0x17):
    """
    Verify offer.
    """
    someip = SOMEIP(data[0:len(SOMEIP())])
    sd = SD(data[len(SOMEIP()):len(data)])
    METHOD_ID_START_BYTE = 2
    METHOD_ID_END_BYTE = 3
    LENGTH_OF_ENTRIES_ARRAY_START_BYTE = 20
    LENGTH_OF_ENTRIES_ARRAY_END_BYTE = 23
    LENGTH_OF_OPTIONS_ARRAY_START_BYTE = 40
    LENGTH_OF_OPTIONS_ARRAY_END_BYTE = 43
    assert someip.srv_id == 0xffff
    method_id = int.from_bytes(data[METHOD_ID_START_BYTE:METHOD_ID_END_BYTE + 1], 'big')
    assert method_id == 0x8100                              #Method ID
    assert someip.client_id == 0x0000
    #assert someip.session_id == settings.session_id
    assert someip.proto_ver == 0x01
    assert someip.iface_ver == 0x01
    assert someip.msg_type  == 0x02
    assert someip.retcode  == 0x00
    length_of_entries_array = int.from_bytes(data[LENGTH_OF_ENTRIES_ARRAY_START_BYTE:LENGTH_OF_ENTRIES_ARRAY_END_BYTE + 1], 'big')
    if (reqInit):
        assert length_of_entries_array == 32                #Length of entries array (stop + subscribe)
    else:
        assert length_of_entries_array == 16                #Length of entries array (a single instance discovered)
    assert sd.flags == 0xc0                                 #Reboot and Unicast flags set.
    assert sd.get_flag('REBOOT') == 0x01
    assert sd.get_flag('UNICAST') == 0x01

    entryArray = copy.copy(sd.entry_array[0])

    assert sd.entry_array[0].type == 0x06                   #Subscribe
    assert sd.entry_array[0].index_1 == 0x0                 #Index1
    assert sd.entry_array[0].index_2 == 0x0                 #Index2
    assert sd.entry_array[0].n_opt_2 == 0x0                 #
    assert sd.entry_array[0].srv_id == 0x63                 #Service ID
    assert sd.entry_array[0].inst_id == 0x13                #Instance ID
    assert sd.entry_array[0].major_ver == major_ver         #Major Version
    if (reqInit):
        assert sd.entry_array[0].ttl == 0x0                 #stop Subscribe
    else:
        assert sd.entry_array[0].ttl == ttl                #TTL
    assert sd.entry_array[0].res == 0                       #
    assert sd.entry_array[0].cnt == 1                       #
    assert sd.entry_array[0].eventgroup_id == eventGroup    #Event Group

    if (reqInit):
        entries = 2
        entryArray.ttl = ttl
        assert entryArray == sd.entry_array[1]
        length_of_options_array = int.from_bytes(data[(LENGTH_OF_OPTIONS_ARRAY_START_BYTE + 16):(LENGTH_OF_OPTIONS_ARRAY_END_BYTE + 16 + 1)], 'big')
    else:
        entries = 1
        length_of_options_array = int.from_bytes(data[LENGTH_OF_OPTIONS_ARRAY_START_BYTE:LENGTH_OF_OPTIONS_ARRAY_END_BYTE + 1], 'big')
    
    if (protocol == protocol_type.UDP_TCP):
        assert length_of_options_array == 24            #Length of options array
        #assert sd.option_array[0].length == 9
        assert sd.entry_array[0].n_opt_1 == 0x2
        assert sd.option_array[0].type == 0x04          #IPv4
        assert sd.option_array[0].addr == network_settings.FUSION_IP
        assert sd.option_array[0].l4_proto == 17        #UDP
        assert sd.option_array[0].port == network_settings.UDP_FUSION_PORT
        assert sd.option_array[1].type == 0x04          #IPv4
        assert sd.option_array[1].addr == network_settings.FUSION_IP
        assert sd.option_array[1].l4_proto == 6         #TCP
        assert sd.option_array[1].port == network_settings.TCP_FUSION_PORT    
    else:
        assert sd.entry_array[0].n_opt_1 == 0x1                 #
        assert length_of_options_array == 12            #Length of options array (the single instance's options info)
        #assert sd.option_array[0].length == 9
        assert sd.option_array[0].type == 0x04          #IPv4
        assert sd.option_array[0].addr == network_settings.FUSION_IP
        if (protocol == protocol_type.TCP):
            assert sd.option_array[0].l4_proto == 6     #TCP
            assert sd.option_array[0].port == network_settings.TCP_FUSION_PORT
        else:
            assert sd.option_array[0].l4_proto == 17    #UDP
            assert sd.option_array[0].port == network_settings.UDP_FUSION_PORT

    verify_sd_serialization(data, entries)
    if session_id != None :
        print(repr(someip))
        # print(someip.session_id)
        # print(session_id)
        assert someip.session_id == session_id
        session_id += 1
        return session_id 

def verify_unsubscribe(data, eventGroup, protocol, settings, major_ver = 0x01, session_id = None):
    """
    Verify offer.
    """
    someip = SOMEIP(data[0:len(SOMEIP())])
    sd = SD(data[len(SOMEIP()):len(data)])
    METHOD_ID_START_BYTE = 2
    METHOD_ID_END_BYTE = 3
    LENGTH_OF_ENTRIES_ARRAY_START_BYTE = 20
    LENGTH_OF_ENTRIES_ARRAY_END_BYTE = 23
    LENGTH_OF_OPTIONS_ARRAY_START_BYTE = 40
    LENGTH_OF_OPTIONS_ARRAY_END_BYTE = 43
    assert someip.srv_id == 0xffff
    method_id = int.from_bytes(data[METHOD_ID_START_BYTE:METHOD_ID_END_BYTE + 1], 'big')
    assert method_id == 0x8100                              #Method ID
    assert someip.client_id == 0x0000
    #assert someip.session_id == settings.session_id
    assert someip.proto_ver == 0x01
    assert someip.iface_ver == 0x01
    assert someip.msg_type  == 0x02
    assert someip.retcode  == 0x00
    length_of_entries_array = int.from_bytes(data[LENGTH_OF_ENTRIES_ARRAY_START_BYTE:LENGTH_OF_ENTRIES_ARRAY_END_BYTE + 1], 'big')
    assert length_of_entries_array == 16                    #Length of entries array (a single instance discovered)
    assert sd.flags == 0xc0                                 #Reboot and Unicast flags set.
    assert sd.get_flag('REBOOT') == 0x01
    assert sd.get_flag('UNICAST') == 0x01
    assert sd.entry_array[0].type == 0x06                   #Subscribe
    assert sd.entry_array[0].index_1 == 0x0                 #Index1
    assert sd.entry_array[0].index_2 == 0x0                 #Index2                #
    assert sd.entry_array[0].n_opt_2 == 0x0                 #
    assert sd.entry_array[0].srv_id == 0x63                 #Service ID
    assert sd.entry_array[0].inst_id == 0x13                #Instance ID
    assert sd.entry_array[0].major_ver == major_ver         #Major Version
    assert sd.entry_array[0].ttl == 0                       #TTL
    assert sd.entry_array[0].res == 0                       #
    assert sd.entry_array[0].cnt == 1                       #
    assert sd.entry_array[0].eventgroup_id == eventGroup    #Event Group

    length_of_options_array = int.from_bytes(data[LENGTH_OF_OPTIONS_ARRAY_START_BYTE:LENGTH_OF_OPTIONS_ARRAY_END_BYTE + 1], 'big')
    
    if (protocol == protocol_type.UDP_TCP):
        assert length_of_options_array == 24            #Length of options array
        #assert sd.option_array[0].length == 9
        assert sd.entry_array[0].n_opt_1 == 0x2 
        assert sd.option_array[0].type == 0x04          #IPv4
        assert sd.option_array[0].addr == network_settings.FUSION_IP
        assert sd.option_array[0].l4_proto == 17        #UDP
        assert sd.option_array[0].port == network_settings.UDP_FUSION_PORT
        assert sd.option_array[1].type == 0x04          #IPv4
        assert sd.option_array[1].addr == network_settings.FUSION_IP
        assert sd.option_array[1].l4_proto == 6         #TCP
        assert sd.option_array[1].port == network_settings.TCP_FUSION_PORT    
    else:
        assert length_of_options_array == 12            #Length of options array (the single instance's options info)
        #assert sd.option_array[0].length == 9
        assert sd.option_array[0].type == 0x04          #IPv4
        assert sd.entry_array[0].n_opt_1 == 0x1                 #
        assert sd.option_array[0].addr == network_settings.FUSION_IP
        if (protocol == protocol_type.TCP):
            assert sd.option_array[0].l4_proto == 6     #TCP
            assert sd.option_array[0].port == network_settings.TCP_FUSION_PORT
        else:
            assert sd.option_array[0].l4_proto == 17    #UDP
            assert sd.option_array[0].port == network_settings.UDP_FUSION_PORT

    verify_sd_serialization(data) 
    if session_id != None :
        assert someip.session_id == session_id
        session_id += 1
        return session_id 

def verify_subscribeAck(data, eventGroup, settings, ttl = 0x17, srv_id=0x0063, major_ver=0x01, session_id = None, inst_id = 0x13, counter = 0x01):
    """
    Verify subscribe ACK.
    """
    someip = SOMEIP(data[0:len(SOMEIP())])
    sd = SD(data[len(SOMEIP()):len(data)])
    METHOD_ID_START_BYTE = 2
    METHOD_ID_END_BYTE = 3
    LENGTH_OF_ENTRIES_ARRAY_START_BYTE = 20
    LENGTH_OF_ENTRIES_ARRAY_END_BYTE = 23
    LENGTH_OF_OPTIONS_ARRAY_START_BYTE = 40
    LENGTH_OF_OPTIONS_ARRAY_END_BYTE = 43
    assert someip.srv_id == 0xffff
    method_id = int.from_bytes(data[METHOD_ID_START_BYTE:METHOD_ID_END_BYTE + 1], 'big')
    assert method_id == 0x8100                              #Method ID
    assert someip.client_id == 0x0000
    assert someip.proto_ver == 0x01
    assert someip.iface_ver == 0x01
    assert someip.msg_type  == 0x02
    assert someip.retcode  == 0x00
    length_of_entries_array = int.from_bytes(data[LENGTH_OF_ENTRIES_ARRAY_START_BYTE:LENGTH_OF_ENTRIES_ARRAY_END_BYTE + 1], 'big')
    assert length_of_entries_array == 16                    #Length of entries array (a single instance discovered)
    assert sd.flags == 0xc0                                 #Reboot and Unicast flags set.
    assert sd.get_flag('REBOOT') == 0x01
    assert sd.get_flag('UNICAST') == 0x01
    assert sd.entry_array[0].type == 0x07                   #Subscribe Ack
    assert sd.entry_array[0].index_1 == 0x0                 #Index1
    assert sd.entry_array[0].index_2 == 0x0                 #Index2
    #assert sd.entry_array[0].n_opt_1 == 0x0                 #
    assert sd.entry_array[0].n_opt_2 == 0x0                 #
    assert sd.entry_array[0].srv_id == srv_id               #Service ID
    assert sd.entry_array[0].inst_id == inst_id             #Instance ID
    assert sd.entry_array[0].major_ver == major_ver         #Major Version
    assert sd.entry_array[0].ttl == ttl                     #TTL
    assert sd.entry_array[0].res == 0                       #Minor Version
    assert sd.entry_array[0].cnt == counter                 #Minor Version
    assert sd.entry_array[0].eventgroup_id == eventGroup    #Minor Version

    length_of_options_array = int.from_bytes(data[LENGTH_OF_OPTIONS_ARRAY_START_BYTE:LENGTH_OF_OPTIONS_ARRAY_END_BYTE + 1], 'big')
    #assert length_of_options_array == 0                     #Length of options array (the single instance's options info)
    
    verify_sd_serialization(data)
    if session_id != None :
        assert someip.session_id == session_id
        session_id += 1
        return session_id 


def verify_subscribeAck_multicast(data, eventGroup, settings, ttl = 0x17):
    """
    Verify subscribe ACK.
    """
    someip = SOMEIP(data[0:len(SOMEIP())])
    sd = SD(data[len(SOMEIP()):len(data)])
    LENGTH_OF_ENTRIES_ARRAY_START_BYTE = 20
    LENGTH_OF_ENTRIES_ARRAY_END_BYTE = 23
    LENGTH_OF_OPTIONS_ARRAY_START_BYTE = 40
    LENGTH_OF_OPTIONS_ARRAY_END_BYTE = 43
    assert someip.srv_id == 0xffff
    assert someip.event_id == 0x0100
    assert someip.client_id == 0x0000
    #assert someip.session_id == settings.session_id #TODO clarify what it should be
    assert someip.proto_ver == 0x01
    assert someip.iface_ver == 0x01
    assert someip.msg_type  == 0x02
    assert someip.retcode  == 0x00
    length_of_entries_array = int.from_bytes(data[LENGTH_OF_ENTRIES_ARRAY_START_BYTE:LENGTH_OF_ENTRIES_ARRAY_END_BYTE + 1], 'big')
    assert length_of_entries_array == 16                    #Length of entries array (a single instance discovered)
    assert sd.flags == 0xc0                                 #Reboot and Unicast flags set.
    assert sd.get_flag('REBOOT') == 0x01
    assert sd.get_flag('UNICAST') == 0x01
    assert sd.entry_array[0].type == 0x07                   #Subscribe Ack
    assert sd.entry_array[0].index_1 == 0x0                 #Index1
    assert sd.entry_array[0].index_2 == 0x0                 #Index2
    assert sd.entry_array[0].n_opt_1 == 0x1                 #
    assert sd.entry_array[0].n_opt_2 == 0x0                 #
    assert sd.entry_array[0].srv_id == 0x63                 #Service ID
    assert sd.entry_array[0].inst_id == 0x13                #Instance ID
    assert sd.entry_array[0].major_ver == 0x01              #Major Version
    assert sd.entry_array[0].ttl == ttl                     #TTL
    assert sd.entry_array[0].res == 0                       #Minor Version
    assert sd.entry_array[0].cnt == 1                       #Minor Version
    assert sd.entry_array[0].eventgroup_id == eventGroup    #Minor Version

    length_of_options_array = int.from_bytes(data[LENGTH_OF_OPTIONS_ARRAY_START_BYTE:LENGTH_OF_OPTIONS_ARRAY_END_BYTE + 1], 'big')
    assert length_of_options_array == 12                    #Length of options array (the single instance's options info)
    #assert sd.option_array[0].length == 9
    assert sd.option_array[0].type == 0x14                  #IPv4 multicast
    assert sd.option_array[0].addr == network_settings.MULTICAST_GROUP
    assert sd.option_array[0].l4_proto == 17                # UDP
    assert sd.option_array[0].port == network_settings.multiple_machines.UDP_FUSION_MULTICAST_PORT

    verify_sd_serialization(data)


def wait_for_logs():
    """
    Wait for logs to be written.
    """
    time.sleep(15)

def validate_logs(log_file, log):
    """
    Validate logs.
    """
    print("checking file:" + log_file)

    with open(log_file, "r") as f:
        os.set_blocking(f.fileno(), False)
        if log in f.read():
            f.close()
            return True

    f.close()
    return False

def create_message_wrong_srv_id(msg_info):
    """
    Send method response.
    """
    msgLen = 0
    if msg_info.payload is not None:
        msgLen = len(msg_info.payload)

    sip = SOMEIP()
    sip.srv_id = 0x03                        #Message ID: Service ID
    if msg_info.type in ("NOTIFICATION", 0x22):
        sip.sub_id = "EVENT_ID"
        sip.event_id = msg_info.message_id      #Message ID: Event ID
    else:
        sip.sub_id = "METHOD_ID"
        sip.method_id = msg_info.message_id     #Message ID: Method ID

    sip.len = 8 + msgLen                        #Length (of the below)
    sip.client_id = msg_info.client_id          #Request ID: Client ID
    sip.session_id = msg_info.session_id        #Request ID: Session ID
    sip.proto_ver = 1                           #Protocol Version
    sip.iface_ver = 1                           #Interface Version
    sip.msg_type = msg_info.type                #Message Type
    sip.retcode = "E_OK"                        #Return Code

    if msg_info.payload is not None:
        sip.add_payload(msg_info.payload)
        if msg_info.type in [0x20, 0x21, 0x22, 0xa0, 0xa1]:
            sip_frags = sip.fragment()
            return sip_frags

    return sip

AFTER_ASYNC_SNIFFER_SLEEP = 0.1
ASYNC_SNIFFER_SLEEP = 1

def verify_close_tcp_connection(settings, sd_multicast_sock, timeout = 30):
    t=scapy.all.AsyncSniffer(iface='eth1', lfilter = lambda x: x.haslayer('TCP') and x['TCP'].flags & 'F', prn=lambda x:x.summary(), count=1, timeout=timeout)
    t.start()
    time.sleep(ASYNC_SNIFFER_SLEEP) 
    send_offerservice(protocol_type.TCP, settings, sd_multicast_sock , 0)       
    t.join() 
    assert any(['F' in str(p['TCP'].flags) for p in t.results]) 
    del t
    time.sleep(AFTER_ASYNC_SNIFFER_SLEEP)

def send_offerservice_multiple_entries(protocol, settings, sock,ttl = 30, type = 0x01, dict={}):
    """
    Send OfferService.
    """
    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    #sip.session_id = 1
    if 'sd_session_id' in dir(settings):
        settings.sd_session_id += 1
        sip.session_id = settings.sd_session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"

    ea1 = SDEntry_Service()
    ea1.type = type
    ea1.srv_id = 0x0063
    ea1.inst_id = 0x0013
    ea1.major_ver = 1
    ea1.ttl = ttl
    ea1.minor_ver=0
    
    ea2 = SDEntry_Service()
    ea2.type = type
    ea2.srv_id = 0x0062
    ea2.inst_id = 0x0012
    ea2.major_ver = 1
    ea2.ttl = ttl
    ea2.minor_ver=0

    sd = SD()

    oa1 = SDOption_IP4_EndPoint()
    oa1.addr = network_settings.RADAR_IP
    oa1.l4_proto = 17    #UDP
    oa1.port = network_settings.UDP_RADAR_PORT
          
    oa2 = SDOption_IP4_EndPoint()
    oa2.addr = network_settings.RADAR_IP
    oa2.l4_proto = 6    #TCP
    oa2.port = network_settings.TCP_RADAR_PORT  
    
    for key in dict.keys():
        if key == ea1.inst_id:
            ea1.index_1=dict[key][0][0]
            ea1.index_2=dict[key][0][1]
            ea1.n_opt_1=dict[key][1][0]
            ea1.n_opt_2=dict[key][1][1]
        elif key == ea2.inst_id:
            ea2.index_1=dict[key][0][0]
            ea2.index_2=dict[key][0][1]
            ea2.n_opt_1=dict[key][1][0]
            ea2.n_opt_2=dict[key][1][1]
            
    sd.set_optionArray([oa1,oa2])
    sd.set_entryArray([ea1,ea2])

    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    offer = sip/sd

    print('\nSending offer service...')
    message = bytes(offer)
    sock.sendto(message,(network_settings.MULTICAST_GROUP,network_settings.SD_PORT))

def verify_subscribe_eventgroups(sd_sock, expected_event_groups: Dict[int, protocol_type], settings, unsubscribe = False, setMajor = False, major_ver = 1):
    '''
    Verify requests to subscribe or unsubscribe for a set of eventgroups,
    and send ACKs.
    '''
    received_event_groups = set()
    expected_event_group_ids = expected_event_groups.keys()
    i = 0
    while received_event_groups < expected_event_group_ids \
        and i < len(expected_event_groups):
        test_step = 'Receive Subscribe for eventgroup...'
        print(test_step)
        data = get_sd_ignore_type(sd_sock, [0x00, 0x01, 0x07])
        event_group = get_event_group(data)
        i += 1
        received_event_groups.add(event_group)
        test_step = 'Verify Subscribe message for eventgroup '+hex(event_group)
        # check other fields except event group here:
        expected_protocol = expected_event_groups[event_group]
        if unsubscribe:
            if setMajor:
                verify_unsubscribe(data, event_group, expected_protocol, settings, major_ver = major_ver)
            else:
                verify_unsubscribe(data, event_group, expected_protocol, settings)
        else:
            if setMajor:
                verify_subscribe(data, event_group, expected_protocol, settings, major_ver = major_ver)
                test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
                send_subscribeAck(event_group, settings, sd_sock, major_ver = major_ver)
            else:
                verify_subscribe(data, event_group, expected_protocol, settings)
                test_step = 'Send Subscribe Ack for eventgroup '+hex(event_group)
                send_subscribeAck(event_group, settings, sd_sock)
        time.sleep(0.2)
    assert received_event_groups == expected_event_group_ids


def verify_subscribe_ack_eventgroups(sd_sock, expected_event_groups, settings, ttl: int = 23, srv_id: int = 99):
    '''
    Verify subscribe ACKs for a set of eventgroups.
    '''
    received_event_groups = set()
    i = 0
    while received_event_groups < expected_event_groups \
        and i < len(expected_event_groups):
        test_step = 'Receive Subscribe ACK for eventgroup...'
        print(test_step)
        data = get_sd_ignore_type(sd_sock, [0x00, 0x01])
        event_group = get_event_group(data)
        i += 1
        received_event_groups.add(event_group)
        test_step = 'Verify Subscribe message for eventgroup '+hex(event_group)
        print(test_step)
        verify_subscribeAck(data, event_group, settings, ttl, srv_id)
        time.sleep(0.2)
    assert received_event_groups == expected_event_groups
