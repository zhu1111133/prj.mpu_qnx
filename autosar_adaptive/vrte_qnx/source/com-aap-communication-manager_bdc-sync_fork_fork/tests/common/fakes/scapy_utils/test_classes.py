############### FAKE ###############
#
# This module is only used for autodoc generation.
# It is necessary to stub the used functions to have a working import chain.
#
############### FAKE ###############

from dataclasses import dataclass
from test_sockets import *

class MethodType(Enum):
    REQUEST = "REQUEST"
    REQUEST_NO_RETURN = "REQUEST_NO_RETURN"

@dataclass
class Instance:
    service_id : int = 0
    instance_id : int = 0
    udp_port : int = 0
    tcp_port : int = 0

@dataclass
class Event:
    event_id : int = 0
    transport_protocol : TransportProtocol = TransportProtocol.UDP

@dataclass
class Method:
    method_id : int = 0
    method_type : MethodType = MethodType.REQUEST
    transport_protocol : TransportProtocol = TransportProtocol.UDP

@dataclass
class EventGroup:
    group_id : int
    events : Event
    multicast_port : int = 0

@dataclass
class Ips:
    src_ip : str
    dst_ip : str

@dataclass
class NotificationSettings:
    instance : Instance
    event : Event
    ips : Ips
    session_id : int = 0
    multicast_port : int = 0

@dataclass
class RequestSettings:
    instance : Instance
    method : Method
    ips : Ips
    client_id : int = 0
    session_id : int = 0
    multicast_port : int = 0