from dataclasses import dataclass
from enum import Enum


class TransportProtocol(Enum):
    UDP = 0
    TCP = 1

@dataclass
class Instance:
    serviceId : int = 0
    instanceId : int = 0
    udpPort : int = 0
    tcpPort : int = 0

@dataclass
class Event:
    eventId : int = 0
    tranportProtocol : TransportProtocol = TransportProtocol.UDP

@dataclass
class EventGroup:
    groupId : int
    events : Event
    multicastPort : int = 0

@dataclass
class Ips:
    srcIp : str
    dstIp : str

@dataclass
class NotificationSettings:
    instance : Instance
    event : Event
    ips : Ips
    sessionId : int = 0
    multicastPort : int = 0