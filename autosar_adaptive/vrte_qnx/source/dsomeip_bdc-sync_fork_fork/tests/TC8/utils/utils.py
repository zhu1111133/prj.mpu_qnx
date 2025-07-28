"""
Common util functions for Send/Receive/Verify scapy someip messages.
"""

# Common network settings for TC8
from gettext import find
from typing import Dict
import network_settings

from scapy.all import *
from enum import Enum
from hashlib import sha256
import time
import copy
class protocol_type(Enum):
    UDP = 0
    TCP = 1
    UDP_TCP = 2
    TP_UDP = 3
    TP_TCP = 4

class source(Enum):
    TESTER = 0
    DUT = 1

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

#
#   Receive
#
def get_message_raw(sock, protocol, timeout = 15.0):
    """
    Receive event notification.
    """
    sock.settimeout(timeout)
    if protocol is protocol_type.UDP:
        raw_response = sock.recv(network_settings.MAX_UDP_SIZE)
    elif protocol is protocol_type.TCP:
        someip_header = sock.recv(network_settings.SOMEIP_HEADER)
        length = int.from_bytes(someip_header[4:8], "big")
        assert (length >= 8)
        data_length = length - 8
        if (data_length > 0):
            someip_data =  sock.recv(data_length)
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
    print(repr(someip))
    
    return someip

def get_sd_msg(sock, timeout = 0):
    """
    Receive multicast message.
    """
    if (timeout > 0):
        sock.settimeout(timeout)
    data = sock.recv(network_settings.MAX_UDP_SIZE)

    someip = SOMEIP(data[0:len(SOMEIP())])
    sd = SD(data[len(SOMEIP()):len(data)])

    return data, someip, sd


#
#   Send
#
def send_findservice(srv_id, inst_id, ttl, protocol, settings, sock, wildcard = False, major_ver = 0x1, minor_ver = 0x00000000, unicast_flag = 0x01):
    """
    Send FindService.
    """
    settings.next_sd_id += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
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
    ea.srv_id = srv_id
    if wildcard:
        ea.inst_id = 0xffff
        ea.major_ver = 0xff
        ea.ttl = 0xffffff
        ea.minor_ver = 0xffffffff
    else:
        ea.inst_id = inst_id
        ea.major_ver = major_ver
        ea.ttl = ttl
        ea.minor_ver = minor_ver

    sd = SD()

    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", unicast_flag)
    sd.set_entryArray(ea)

    find = sip/sd

    print('\nSending find service...')
    message = bytes(find)
    sock.sendto(message,(network_settings.MULTICAST_GROUP,network_settings.SD_PORT))

def send_subscribe(srv_id, inst_id, ttl, eventGroup, port, protocol, settings, sock, session_id = None, major_ver=0x01, reqInit = True):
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
    ea.inst_id = inst_id
    ea.major_ver = major_ver
    ea.ttl = ttl
    ea.res = 0
    ea.cnt = 0
    ea.eventgroup_id = eventGroup

    oa = SDOption_IP4_EndPoint()
    oa.type = 4 #IP4 Endpoint
    oa.addr = network_settings.TESTER_IP
    sd = SD()
    if (protocol == protocol_type.UDP):
        oa.l4_proto = 17    #UDP
    elif (protocol == protocol_type.TCP):
        oa.l4_proto = 6     #TCP
    oa.port = port
    ea.n_opt_1=0x1
    sd.set_optionArray(oa)
        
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
    sock.sendto(message,(network_settings.DUT_IP,network_settings.SD_PORT))
    if session_id != None :
        return session_id

def create_message(msg_info, srv_id, retcode="E_OK", fragsize=1392, iface_ver=1):
    """
    Create message.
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

def send_message(data, protocol, settings, sock, dst_port):
    """
    Send message.
    """
    if protocol is protocol_type.TCP:
        message = bytes(data)
        sock.sendall(message)
    elif protocol is protocol_type.UDP:
        message = bytes(data)
        sock.sendto(message,(network_settings.DUT_IP,dst_port))
    elif protocol is protocol_type.TP_UDP:
        for frag in data:
            message = bytes(frag)
            time.sleep(0.005)
            sock.sendto(message,(network_settings.DUT_IP,dst_port))
    elif protocol is protocol_type.TP_TCP:
        print("Not yet implemented...")
    else:
        print("Error: Invalid protocol type: " + str(protocol))
    settings.session_id += 1


#
#   Check for sd elements
#
def check_sd_srv_id(sd, srv_id):
    ret = False

    if sd.entry_array[0].srv_id == srv_id:
       ret = True

    return ret

def check_inst_id(sd, inst_id):
    ret = False

    if sd.entry_array[0].inst_id == inst_id:
       return True

    return ret

def check_entry_type(sd, entry_type):
    ret = False

    if sd.entry_array[0].type == entry_type:
       return True

    return ret

def check_ttl(sd, ttl):
    ret = False

    if sd.entry_array[0].ttl == ttl:
       return True

    return ret

def check_option_length(sd, option_length):
    ret = False

    if sd.option_array[0].len == option_length:
       return True

    return ret

def check_option_type(sd, option_type):
    ret = False

    if sd.option_array[0].type == option_type:
       return True

    return ret


#
#   Check for someip elements
#
def check_srv_id(someip, srv_id):
    ret = False

    if someip.srv_id == srv_id:
       return True

    return ret

def check_event_id(someip, event_id):
    ret = False

    if someip.event_id == event_id:
       return True

    return ret

def check_method_id(someip, method_id):
    ret = False

    if someip.method_id == method_id:
       return True

    return ret

def check_client_id(someip, client_id):
    ret = False

    if someip.client_id == client_id:
       return True

    return ret

def check_session_id(someip, session_id):
    ret = False

    if someip.session_id == session_id:
       return True

    return ret

def check_proto_ver(someip, proto_ver):
    ret = False

    if someip.proto_ver == proto_ver:
       return True

    return ret


def check_retcode(someip, retcode):
    ret = False

    if someip.retcode == retcode:
       return True

    return ret


#
#   Utility functions called by many TC8 tests
#
def receive_offerservice_for_dut_control_service(multicast_sd_sock):
    """
    Receives offerservice of DUT Sever Control Service.
    This function is used at the beginning of each TC8 test.
    """
    srv_id = 0xfff0
    inst_id = 0x0001
    entry_type = 0x01
    ttl = 0x0a

    data, someip_data, sd_data = get_sd_msg(multicast_sd_sock, 180)
    ret = check_sd_message(sd_data, srv_id, inst_id, entry_type, ttl)
    assert ret == True


def call_server_service_activate(fff0_0001_udp_port_sock, settings, payload):
    """
    This function enables service specified in payload.
    """
    srv_id = 0xfff0
    m_id = 0x7f00
    c_id = 0x0001

    data = create_message(someip_msg_info(m_id, c_id, settings.session_id, 0x01, payload), srv_id)
    send_message(data, protocol_type.UDP, settings, fff0_0001_udp_port_sock, network_settings.FFF0_0001_UDP_PORT)

def call_server_service_deactivate(fff0_0001_udp_port_sock, settings, payload):
    """
    This function disables service specified in payload.
    """
    srv_id = 0xfff0
    m_id = 0x7f01
    c_id = 0x0001

    data = create_message(someip_msg_info(m_id, c_id, settings.session_id, 0x01, payload), srv_id)
    send_message(data, protocol_type.UDP, settings, fff0_0001_udp_port_sock, network_settings.FFF0_0001_UDP_PORT)

def receive_sd_message(srv_id, inst_id, entry_type, ttl, sock, retry_cnt=60):
    """
    This function receives SD message specified by the argument.
    Asserts if the message cannot be received after retries.
    """
    ret = False
    cnt = 0

    while ((ret == False) and (cnt < retry_cnt)):
        data, someip_data, sd_data = get_sd_msg(sock, 10)
        ret = check_sd_message(sd_data, srv_id, inst_id, entry_type, ttl)
        cnt = cnt + 1

    assert ret == True

    return sd_data, someip_data

def check_sd_message(sd, srv_id, inst_id, entry_type, ttl):
    """
    This function checks if the SD message matches each element(Service ID, Instance ID, Entry Type, TTL) of the argument.
    """
    ret = False

    if check_sd_srv_id(sd, srv_id)       and \
       check_inst_id(sd, inst_id)        and \
       check_entry_type(sd, entry_type)  and \
       check_ttl(sd, ttl):
        ret = True

    return ret
