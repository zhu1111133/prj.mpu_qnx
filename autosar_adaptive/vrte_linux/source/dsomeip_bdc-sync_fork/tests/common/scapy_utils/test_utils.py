from time import sleep
from scapy.layers.inet import *
from scapy.contrib.automotive.someip import *
from scapy.sendrecv import *
from test_classes import *

SD_PORT = 30490
MULTICAST_IP = '224.244.224.245'
MAX_UDP_SIZE = 65507

NEXT_IP_ID = 1
NEXT_SIP_SESSION_ID = 1

def createMulticastSocket(port = SD_PORT):
    # Setup multicast socket
    serverAddress = ('', port)
    sdSock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sdSock.bind(serverAddress)

    # Tell the operating system to add the socket to
    # the sd group on all interfaces.
    group = socket.inet_aton(MULTICAST_IP)
    mreq = struct.pack('4sL', group, socket.INADDR_ANY)
    sdSock.setsockopt(socket.IPPROTO_IP, socket.IP_ADD_MEMBERSHIP, mreq)
    return sdSock

def createServerSocket(srcIp, port):
    serverSock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    serverAddress = (srcIp,port)
    serverSock.bind(serverAddress)
    serverSock.setsockopt(socket.SOL_SOCKET, socket.SO_LINGER, struct.pack('ii', 1, 0))
    serverSock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    serverSock.listen(2)
    return serverSock

def createClientSocket(srcIp, port, protocol = TransportProtocol.UDP):
    if protocol == TransportProtocol.UDP:
        clientSock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    else:
        clientSock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    
    clientAddress = (srcIp, port)
    clientSock.bind(clientAddress)
    clientSock.setsockopt(socket.SOL_SOCKET, socket.SO_LINGER, struct.pack('ii', 1, 0))
    clientSock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    return clientSock

def getSdMessage(sdSocket, timeout = 0):
    if timeout > 0:
        sdSocket.settimeout(timeout)
    rawResponse = sdSocket.recv(MAX_UDP_SIZE)
    sip = SOMEIP(rawResponse[:len(SOMEIP())])
    sd = SD(rawResponse[len(SOMEIP()):])
    return sip, sd

def getRawMessage(socket, timeout = 0):
    if timeout > 0:
        socket.settimeout(timeout)
    rawResponse = socket.recv(MAX_UDP_SIZE)
    return rawResponse

def offerService(instance, srcIp):
    global NEXT_IP_ID
    global NEXT_SIP_SESSION_ID
    u = UDP(sport=SD_PORT, dport=SD_PORT)
    i = IP(src=srcIp, dst=MULTICAST_IP)
    i.flags.DF = True
    i.ttl = 1
    i.id = NEXT_IP_ID
    NEXT_IP_ID += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    sip.session_id = NEXT_SIP_SESSION_ID
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"
    NEXT_SIP_SESSION_ID += 1

    ea = SDEntry_Service()
    ea.type = 0x01  # Offer service
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_2=0x0
    ea.srv_id = instance.serviceId
    ea.inst_id = instance.instanceId
    ea.major_ver = 1
    ea.ttl = 30
    ea.minor_ver=0

    endpointOptions = []
    if(instance.udpPort != 0):
        oa = SDOption_IP4_EndPoint()
        oa.addr = srcIp
        oa.l4_proto = 0x11    #UDP
        oa.port = instance.udpPort
        endpointOptions += oa
    if(instance.tcpPort != 0):
        oa = SDOption_IP4_EndPoint()
        oa.addr = srcIp
        oa.l4_proto = 0x06     #TCP
        oa.port = instance.tcpPort
        endpointOptions += oa

    ea.n_opt_1 = len(endpointOptions)

    sd = SD()
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.set_entryArray(ea)
    sd.set_optionArray(endpointOptions)

    offer = i/u/sip/sd
    send(offer)

def findService(instance, srcIp, wildcard = False):
    global NEXT_IP_ID
    global NEXT_SIP_SESSION_ID
    u = UDP(sport=SD_PORT, dport=SD_PORT)
    i = IP(src=srcIp, dst=MULTICAST_IP)
    i.flags.DF = True
    i.ttl = 1
    i.id = NEXT_IP_ID
    NEXT_IP_ID += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    sip.session_id = NEXT_SIP_SESSION_ID
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"
    NEXT_SIP_SESSION_ID += 1

    ea = SDEntry_Service()
    ea.type = 0x00 #Find
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_1=0x0
    ea.n_opt_2=0x0
    ea.srv_id = instance.serviceId
    if wildcard:
        ea.inst_id = 0xffff
        ea.major_ver = 0xff
        ea.ttl = 0xffffff
        ea.minor_ver= 0xffffffff
    else:
        ea.inst_id = instance.instanceId
        ea.major_ver = 0x01
        ea.ttl = 30
        ea.minor_ver= 0x00000000

    sd = SD()
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.set_entryArray(ea)

    find = i/u/sip/sd
    send(find)

def subscribe(instance, ips, eventGroups):
    global NEXT_IP_ID
    global NEXT_SIP_SESSION_ID
    for eventGroup in eventGroups:
        u = UDP(sport=SD_PORT, dport=SD_PORT)
        i = IP(src=ips.srcIp, dst=ips.dstIp)
        i.flags.DF = True
        i.ttl = 64
        i.id = NEXT_IP_ID
        NEXT_IP_ID += 1

        sip = SOMEIP()
        sip.srv_id = 0xffff
        sip.method_id = 0x8100
        sip.client_id = 0x0
        sip.session_id = NEXT_SIP_SESSION_ID
        sip.iface_ver = 1
        sip.proto_ver = 1
        sip.msg_type = "NOTIFICATION"
        sip.retcode = "E_OK"
        NEXT_SIP_SESSION_ID += 1

        ea = SDEntry_EventGroup()
        ea.type = 0x06 #Subscribe
        ea.index_1=0x0
        ea.index_2=0x0
        ea.n_opt_2=0x0
        ea.srv_id = instance.serviceId
        ea.inst_id = instance.instanceId
        ea.major_ver = 1
        ea.ttl = 23
        ea.res = 0
        ea.cnt = 1
        ea.eventgroup_id = eventGroup.groupId

        endpointOptions = []
        transportProtocols = set()
        for event in eventGroup.events:
            if (event.tranportProtocol == TransportProtocol.UDP) and (TransportProtocol.UDP not in transportProtocols):
                oa = SDOption_IP4_EndPoint()
                oa.type = 4 #IP4 Endpoint
                oa.addr = ips.srcIp
                oa.l4_proto = 0x11    #UDP
                oa.port = instance.udpPort
                endpointOptions += oa
                transportProtocols.add(TransportProtocol.UDP)
            elif (event.tranportProtocol == TransportProtocol.TCP) and (TransportProtocol.TCP not in transportProtocols):
                oa = SDOption_IP4_EndPoint()
                oa.type = 4 #IP4 Endpoint
                oa.addr = ips.srcIp
                oa.l4_proto = 0x06     #TCP
                oa.port = instance.tcpPort
                endpointOptions += oa
                transportProtocols.add(TransportProtocol.TCP)

        ea.n_opt_1 = len(endpointOptions)

        sd = SD()
        sd.set_flag("REBOOT", 0x01)
        sd.set_flag("UNICAST", 0x01)
        sd.set_entryArray(ea)
        sd.set_optionArray(endpointOptions)

        subscribe = i/u/sip/sd

        print('\nSending subscribe service...')
        send(subscribe)


def sendSubscribeAck(instance, srcIp, dstIp, eventGroup):
    global NEXT_IP_ID
    global NEXT_SIP_SESSION_ID
    u = UDP(sport=SD_PORT, dport=SD_PORT)
    i = IP(src=srcIp, dst=dstIp)
    i.flags.DF = True
    i.ttl = 64
    i.id = NEXT_IP_ID
    NEXT_IP_ID += 1

    sip = SOMEIP()
    sip.srv_id = 0xffff
    sip.method_id = 0x8100
    sip.client_id = 0x0
    sip.session_id = NEXT_SIP_SESSION_ID
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"
    NEXT_SIP_SESSION_ID += 1

    ea = SDEntry_EventGroup()
    ea.type = 0x07 #Subscribe Ack
    ea.index_1=0x0
    ea.index_2=0x0
    ea.n_opt_2=0x0
    ea.srv_id = instance.serviceId
    ea.inst_id = instance.instanceId
    ea.major_ver = 1
    ea.ttl = 23
    ea.res = 0
    ea.cnt = 1
    ea.eventgroup_id = eventGroup.groupId

    sd = SD()
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)

    options = []
    if eventGroup.multicastPort > 0:
        oa = SDOption_IP4_Multicast()
        oa.type = 20 #IP4 Multicast
        oa.addr = MULTICAST_IP
        oa.l4_proto = 0x11    #UDP
        oa.port = eventGroup.multicastPort
        options += oa

    ea.n_opt_1 = len(options)
    sd.set_entryArray(ea)
    sd.set_optionArray(options)

    subscribeAck = i/u/sip/sd
    send(subscribeAck)

def sendNotification(socket, notificationSettings, payload):
    sip = SOMEIP()
    sip.srv_id = notificationSettings.instance.serviceId
    sip.sub_id = "EVENT_ID"
    sip.event_id = notificationSettings.event.eventId
    sip.client_id = 0x0
    sip.session_id = notificationSettings.sessionId
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"
    sip.add_payload(bytes(payload))

    if notificationSettings.event.tranportProtocol == TransportProtocol.UDP:
        global NEXT_IP_ID
        i = IP(src=notificationSettings.ips.srcIp, dst=notificationSettings.ips.dstIp)
        i.flags.DF = True
        i.ttl = 64
        i.id = NEXT_IP_ID
        NEXT_IP_ID += 1
        if notificationSettings.multicastPort > 0:
            u = UDP(sport=notificationSettings.instance.udpPort, dport=notificationSettings.multicastPort)
        else:
            u = UDP(sport=notificationSettings.instance.udpPort, dport=notificationSettings.instance.udpPort)
        notif = i/u/sip
        send(notif)
    else:
        assert socket != None
        socket.sendall(bytes(sip))


def sendS2SNotification(socket, notificationSettings, payload):
    s2s = bytearray([])
    s2s.append(notificationSettings.instance.serviceId >> 8)
    s2s.append(notificationSettings.instance.serviceId & 0xFF)
    s2s.append((notificationSettings.event.eventId >> 8) | 0x80)
    s2s.append(notificationSettings.event.eventId & 0xFF)
    payloadLen = len(payload)
    s2s.append(payloadLen >> 24)
    s2s.append((payloadLen >> 16) & 0xFF)
    s2s.append((payloadLen >> 8) & 0xFF)
    s2s.append(payloadLen & 0xFF)
    s2s.extend(payload)

    if notificationSettings.event.tranportProtocol == TransportProtocol.UDP:
        global NEXT_IP_ID
        i = IP(src=notificationSettings.ips.srcIp, dst=notificationSettings.ips.dstIp)
        i.flags.DF = True
        i.ttl = 64
        i.id = NEXT_IP_ID
        NEXT_IP_ID += 1
        if notificationSettings.multicastPort > 0:
            u = UDP(sport=notificationSettings.instance.udpPort, dport=notificationSettings.multicastPort)
        else:
            u = UDP(sport=notificationSettings.instance.udpPort, dport=notificationSettings.instance.udpPort)
        notif = i/u/s2s
        send(notif)
    else:
        assert socket != None
        socket.sendall(bytes(s2s))

def waitForFindService(sdSocket, instance):
    _, sd = getSdMessage(sdSocket, 120)
    # Check that this sd message is a find service
    assert sd.entry_array[0].type == 0x00
    # Check that is the expected serviceId
    assert sd.entry_array[0].srv_id == instance.serviceId
    # Check that is the expected instanceId
    assert sd.entry_array[0].inst_id == 0xffff or sd.entry_array[0].inst_id == instance.instanceId

def waitForOfferService(sdSocket, instance):
    _, sd = getSdMessage(sdSocket, 120)
    # Check that this sd message is a offer service
    assert sd.entry_array[0].type == 0x01
    # Check that is the expected serviceId
    assert sd.entry_array[0].srv_id == instance.serviceId
    # Check that is the expected instanceId
    assert sd.entry_array[0].inst_id == instance.instanceId

def waitForSubscribes(sdSocket, instance, eventGroups, srcIp, ignoreCyclicSdMessages = True):
    i = 0
    ackEventGroups = set()
    expectedGroupIds = set([x.groupId for x in eventGroups])
    while i < len(eventGroups):
        _, sd = getSdMessage(sdSocket, 30)
        if ignoreCyclicSdMessages and (sd.entry_array[0].type == 0x01 or sd.entry_array[0].type == 0x00):
            continue
        # Check that this sd message is a subscribe
        assert sd.entry_array[0].type == 0x06
        # Check that is the expected serviceId
        assert sd.entry_array[0].srv_id == instance.serviceId
        # Check that is the expected instanceId
        assert sd.entry_array[0].inst_id == instance.instanceId
        # Check that is one of the eventGroupIds
        eventGroup = [x for x in eventGroups if x.groupId == sd.entry_array[0].eventgroup_id]
        assert len(eventGroup) == 1
        sendSubscribeAck(instance, srcIp, sd.option_array[0].addr, eventGroup[0])
        ackEventGroups.add(sd.entry_array[0].eventgroup_id)
        i += 1
    assert ackEventGroups == expectedGroupIds

def waitForSubscribeAck(sdSocket, instance, eventGroups, ignoreCyclicSdMessages = True):
    i = 0
    ackEventGroups = set()
    expectedGroupIds = set([x.groupId for x in eventGroups])
    while i < len(eventGroups):
        _, sd = getSdMessage(sdSocket, 30)
        if ignoreCyclicSdMessages and (sd.entry_array[0].type == 0x01 or sd.entry_array[0].type == 0x00):
            continue
        # Check that this sd message is a subscribe ack
        assert sd.entry_array[0].type == 0x07
        # Check that is the expected serviceId
        assert sd.entry_array[0].srv_id == instance.serviceId
        # Check that is the expected instanceId
        assert sd.entry_array[0].inst_id == instance.instanceId
        # Check that is one of the eventGroupIds
        eventGroup = [x for x in eventGroups if x.groupId == sd.entry_array[0].eventgroup_id]
        assert len(eventGroup) == 1
        ackEventGroups.add(sd.entry_array[0].eventgroup_id)
        i += 1
    assert ackEventGroups == expectedGroupIds

def waitForNotification(socket, notificationSettings, expectedPayload, timeout=5):
    rawMessage = getRawMessage(socket, timeout)
    sip = SOMEIP(rawMessage[:len(SOMEIP())])
    payload = rawMessage[len(SOMEIP()):]
    assert sip.srv_id == notificationSettings.instance.serviceId
    assert sip.sub_id == 1 # EVENT_ID
    assert sip.event_id == notificationSettings.event.eventId
    assert sip.session_id == notificationSettings.sessionId
    assert sip.msg_type == SOMEIP.TYPE_NOTIFICATION
    assert sip.retcode == SOMEIP.RET_E_OK
    assert payload == expectedPayload


def waitForS2SNotification(socket, notificationSettings, expectedPayload, timeout=5):
    rawMessage = getRawMessage(socket, timeout)
    assert rawMessage[0] == (notificationSettings.instance.serviceId >> 8)
    assert rawMessage[1] == (notificationSettings.instance.serviceId & 0xFF)
    assert rawMessage[2] == ((notificationSettings.event.eventId >> 8) | 0x80)
    assert rawMessage[3] == (notificationSettings.event.eventId & 0xFF)
    payloadLen = len(expectedPayload)
    assert rawMessage[4] == (payloadLen >> 24)
    assert rawMessage[5] == ((payloadLen >> 16) & 0xFF)
    assert rawMessage[6] == ((payloadLen >> 8) & 0xFF)
    assert rawMessage[7] == (payloadLen & 0xFF)
    assert rawMessage[8:] == expectedPayload

