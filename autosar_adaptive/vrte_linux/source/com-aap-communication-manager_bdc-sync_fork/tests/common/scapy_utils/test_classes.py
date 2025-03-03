from dataclasses import dataclass
from test_sockets import *

class MethodType(Enum):
    """
    Method types.
    """
    REQUEST = "REQUEST"
    REQUEST_NO_RETURN = "REQUEST_NO_RETURN"

@dataclass
class Instance:
    """
    Instance properties.
    """
    service_id : int = 0
    instance_id : int = 0
    udp_port : int = 0
    tcp_port : int = 0

@dataclass
class Event:
    """
    Event properties.
    """
    event_id : int = 0
    transport_protocol : TransportProtocol = TransportProtocol.UDP

@dataclass
class Method:
    """
    Method properties.
    """
    method_id : int = 0
    method_type : MethodType = MethodType.REQUEST
    transport_protocol : TransportProtocol = TransportProtocol.UDP

@dataclass
class EventGroup:
    """
    Event Group properties.
    """
    group_id : int
    events : Event
    multicast_port : int = 0

@dataclass
class Ips:
    """
    Composition of the source and destination ip.
    """
    src_ip : str
    dst_ip : str

@dataclass
class NotificationSettings:
    """
    Notification properties.
    """
    instance : Instance
    event : Event
    ips : Ips
    session_id : int = 0
    multicast_port : int = 0

@dataclass
class RequestSettings:
    """
    Request properties.
    """
    instance : Instance
    method : Method
    ips : Ips
    client_id : int = 0
    session_id : int = 0
    multicast_port : int = 0