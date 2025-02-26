from scapy.contrib.automotive.someip import *
from test_classes import *
from cryptography.hazmat.primitives import cmac
from cryptography.hazmat.primitives.ciphers import algorithms
from cryptography.hazmat.backends import default_backend
from base64 import b64decode

# Session id used for SD messages.
NEXT_SIP_SESSION_ID = 1

def get_sd_message(socket, timeout = 120):
    """
    Helper function to read a SD message.
    """
    if timeout > 0:
        socket.settimeout(timeout)
    raw_response = socket.recv(MAX_UDP_SIZE)
    sip = SOMEIP(raw_response[:len(SOMEIP())])
    sd = SD(raw_response[len(SOMEIP()):])
    return sip, sd

def get_raw_message(socket, timeout = 120):
    """
    Helper function to read a raw message from a socket.
    """
    if timeout > 0:
        socket.settimeout(timeout)
    raw_response = socket.recv(MAX_UDP_SIZE)
    return raw_response

def offer_service(socket, instance, src_ip, ttl = 30):
    """
    Helper function to offer a service.
    Should be used when an adaptive application performs a find.
    """
    global NEXT_SIP_SESSION_ID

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
    ea.srv_id = instance.service_id
    ea.inst_id = instance.instance_id
    ea.major_ver = 1
    ea.ttl = ttl
    ea.minor_ver=0

    endpoint_options = []
    if(instance.udp_port != 0):
        oa = SDOption_IP4_EndPoint()
        oa.addr = src_ip
        oa.l4_proto = 0x11    #UDP
        oa.port = instance.udp_port
        endpoint_options += oa
    if(instance.tcp_port != 0):
        oa = SDOption_IP4_EndPoint()
        oa.addr = src_ip
        oa.l4_proto = 0x06     #TCP
        oa.port = instance.tcp_port
        endpoint_options += oa

    ea.n_opt_1 = len(endpoint_options)

    sd = SD()
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.flags += 32  # Explicit Initial Data Control Flag 
    sd.set_entryArray(ea)
    sd.set_optionArray(endpoint_options)

    socket.sendto(bytes(sip/sd), (MULTICAST_IP, SD_PORT))

def stop_offer_service(socket, instance, src_ip):
    offer_service(socket, instance, src_ip, 0)

def find_service(socket, instance, wildcard = False):
    """
    Helper function to find a service.
    Should be used to trigger an offer from adaptive machine.
    """
    global NEXT_SIP_SESSION_ID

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
    ea.srv_id = instance.service_id
    if wildcard:
        ea.inst_id = 0xffff
        ea.major_ver = 0xff
        ea.ttl = 0xffffff
        ea.minor_ver= 0xffffffff
    else:
        ea.inst_id = instance.instance_id
        ea.major_ver = 0x01
        ea.ttl = 30
        ea.minor_ver= 0x00000000

    sd = SD()
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.flags += 32  # Explicit Initial Data Control Flag 
    sd.set_entryArray(ea)

    socket.sendto(bytes(sip/sd), (MULTICAST_IP, SD_PORT))

def subscribe(socket, instance, ips, event_groups):
    """
    Helper function to subscribe to event_groups.
    Should be used when we want to subscribe to events provided by an adaptive app.
    """
    global NEXT_SIP_SESSION_ID
    for event_group in event_groups:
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
        ea.srv_id = instance.service_id
        ea.inst_id = instance.instance_id
        ea.major_ver = 1
        ea.ttl = 23
        ea.res = 0
        ea.cnt = 1
        ea.eventgroup_id = event_group.group_id

        endpoint_options = []
        transport_protocols = set()
        for event in event_group.events:
            if (event.transport_protocol == TransportProtocol.UDP) and (TransportProtocol.UDP not in transport_protocols):
                oa = SDOption_IP4_EndPoint()
                oa.type = 4 #IP4 Endpoint
                oa.addr = ips.src_ip
                oa.l4_proto = 0x11    #UDP
                oa.port = instance.udp_port
                endpoint_options += oa
                transport_protocols.add(TransportProtocol.UDP)
            elif (event.transport_protocol == TransportProtocol.TCP) and (TransportProtocol.TCP not in transport_protocols):
                oa = SDOption_IP4_EndPoint()
                oa.type = 4 #IP4 Endpoint
                oa.addr = ips.src_ip
                oa.l4_proto = 0x06     #TCP
                oa.port = instance.tcp_port
                endpoint_options += oa
                transport_protocols.add(TransportProtocol.TCP)

        ea.n_opt_1 = len(endpoint_options)

        sd = SD()
        sd.set_flag("REBOOT", 0x01)
        sd.set_flag("UNICAST", 0x01)
        sd.flags += 32  # Explicit Initial Data Control Flag 
        sd.set_entryArray(ea)
        sd.set_optionArray(endpoint_options)

        print('\nSending subscribe service...')
        socket.sendto(bytes(sip/sd), (ips.dst_ip, SD_PORT))

def send_subscribe_ack(socket, instance, dst_ip, event_group):
    """
    Helper function to send back Ack to a subscribe request.
    This is done automatically from wait_for_subscribes(...).
    """
    global NEXT_SIP_SESSION_ID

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
    ea.srv_id = instance.service_id
    ea.inst_id = instance.instance_id
    ea.major_ver = 1
    ea.ttl = 23
    ea.res = 0
    ea.cnt = 1
    ea.eventgroup_id = event_group.group_id

    sd = SD()
    sd.set_flag("REBOOT", 0x01)
    sd.set_flag("UNICAST", 0x01)
    sd.flags += 32  # Explicit Initial Data Control Flag 

    options = []
    if event_group.multicast_port > 0:
        oa = SDOption_IP4_Multicast()
        oa.type = 20 #IP4 Multicast
        oa.addr = MULTICAST_IP
        oa.l4_proto = 0x11    #UDP
        oa.port = event_group.multicast_port
        options += oa

    ea.n_opt_1 = len(options)
    sd.set_entryArray(ea)
    sd.set_optionArray(options)

    socket.sendto(bytes(sip/sd), (dst_ip, SD_PORT))

def send_notification(socket, notification_settings, payload):
    """
    Helper function to send notifications.
    Should be used after the adaptive application has subscribed to the notification.
    """
    sip = SOMEIP()
    sip.srv_id = notification_settings.instance.service_id
    sip.sub_id = "EVENT_ID"
    sip.event_id = notification_settings.event.event_id
    sip.client_id = 0x0
    sip.session_id = notification_settings.session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = "NOTIFICATION"
    sip.retcode = "E_OK"
    sip.add_payload(bytes(payload))

    if notification_settings.event.transport_protocol == TransportProtocol.UDP:
        port = notification_settings.instance.udp_port
        if notification_settings.multicast_port > 0:
            port = notification_settings.multicast_port
        socket.sendto(bytes(sip), (notification_settings.ips.dst_ip, port))
    else:
        socket.sendall(bytes(sip))

def send_s2s_notification(socket, notification_settings, payload):
    """
    Helper function to send s2s notifications.
    Should be used after the adaptive application has subscribed to the notification.
    """
    s2s = bytearray([])
    s2s.append(notification_settings.instance.service_id >> 8)
    s2s.append(notification_settings.instance.service_id & 0xFF)
    s2s.append((notification_settings.event.event_id >> 8) | 0x80)
    s2s.append(notification_settings.event.event_id & 0xFF)
    payload_len = len(payload)
    s2s.append(payload_len >> 24)
    s2s.append((payload_len >> 16) & 0xFF)
    s2s.append((payload_len >> 8) & 0xFF)
    s2s.append(payload_len & 0xFF)
    s2s.extend(payload)

    if notification_settings.event.transport_protocol == TransportProtocol.UDP:
        port = notification_settings.instance.udp_port
        if notification_settings.multicast_port > 0:
            port = notification_settings.multicast_port
        socket.sendto(bytes(s2s), (notification_settings.ips.dst_ip, port))
    else:
        socket.sendall(bytes(s2s))

def send_request(socket, request_settings, payload):
    """
    Helper function to simulate a method call.
    """
    sip = SOMEIP()
    sip.srv_id = request_settings.instance.service_id
    sip.sub_id = "METHOD_ID"
    sip.method_id = request_settings.method.method_id
    sip.client_id = request_settings.client_id
    sip.session_id = request_settings.session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = request_settings.method.method_type.value
    sip.retcode = "E_OK"
    sip.add_payload(bytes(payload))
    if request_settings.method.transport_protocol == TransportProtocol.UDP:
        port = request_settings.instance.udp_port
        if request_settings.multicast_port > 0:
            port = request_settings.multicast_port
        socket.sendto(bytes(sip), (request_settings.ips.dst_ip, port))
    else:
        socket.sendall(bytes(sip))

def send_response(socket, response_settings, payload, msg_type="RESPONSE", retcode="E_OK"):
    """
    Helper function to simulate a method reply.
    """
    sip = SOMEIP()
    sip.srv_id = response_settings.instance.service_id
    sip.sub_id = "METHOD_ID"
    sip.method_id = response_settings.method.method_id
    sip.client_id = response_settings.client_id
    sip.session_id = response_settings.session_id
    sip.iface_ver = 1
    sip.proto_ver = 1
    sip.msg_type = msg_type
    sip.retcode = retcode
    sip.add_payload(bytes(payload))

    if response_settings.method.transport_protocol == TransportProtocol.UDP:
        port = response_settings.instance.udp_port
        if response_settings.multicast_port > 0:
            port = response_settings.multicast_port
        socket.sendto(bytes(sip), (response_settings.ips.dst_ip, port))
    else:
        socket.sendall(bytes(sip))

def wait_for_find_service(socket, instance, ignore_offer_service = True):
    """
    Helper function that waits until the adaptive app performs a find_service.
    """
    while True:
        _, sd = get_sd_message(socket, 120)
        if ignore_offer_service and (sd.entry_array[0].type == 0x01):
            continue
        # Check that this sd message is a find service
        assert sd.entry_array[0].type == 0x00
        # Check that is the expected service_id
        assert sd.entry_array[0].srv_id == instance.service_id
        # Check that is the expected instance_id
        assert sd.entry_array[0].inst_id == 0xffff or sd.entry_array[0].inst_id == instance.instance_id
        break

def wait_for_offer_service(socket, instance, ignore_stop_find_service = True):
    """
    Helper function that waits until the adaptive app performs a offer_service.
    """
    while True:
        _, sd = get_sd_message(socket, 120)
        if ignore_stop_find_service and (sd.entry_array[0].type == 0x00):
            continue
        # Check that this sd message is a offer service
        assert sd.entry_array[0].type == 0x01
        # Check that is the expected service_id
        assert sd.entry_array[0].srv_id == instance.service_id
        # Check that is the expected instance_id
        assert sd.entry_array[0].inst_id == instance.instance_id
        # Check that is not stop offer
        assert sd.entry_array[0].ttl > 0
        break

def wait_for_stop_offer_service(socket, instance, ignore_stop_find_service = True):
    """
    Helper function that waits until the adaptive app performs a stopOfferService.
    """
    while True:
        _, sd = get_sd_message(socket, 120)
        if (ignore_stop_find_service and (sd.entry_array[0].type == 0x00)) or (sd.entry_array[0].ttl > 0):
            continue
        # Check that this sd message is a offer service
        assert sd.entry_array[0].type == 0x01
        # Check that is the expected service_id
        assert sd.entry_array[0].srv_id == instance.service_id
        # Check that is the expected instance_id
        assert sd.entry_array[0].inst_id == instance.instance_id
        break

def wait_for_subscribes(socket, instance, event_groups, ignore_cyclic_sd_messages = True):
    """
    Helper function that waits until the adaptive app perform subscribe.
    Positive Ack will be automatically be send back.
    """
    i = 0
    ack_event_groups = set()
    expected_group_ids = set([x.group_id for x in event_groups])
    while i < len(event_groups):
        _, sd = get_sd_message(socket, 30)
        # skip over startOffer, stopOffer and unsubscribe messages
        if (ignore_cyclic_sd_messages and (sd.entry_array[0].type == 0x01 or sd.entry_array[0].type == 0x00)) or (len(sd.entry_array) == 1 and sd.entry_array[0].ttl == 0):
            continue
        if len(sd.entry_array) == 1: # If len(sd.entry_array) == 1, the subscribe message is at sd.entry_array[0]
            sd_event_group = sd.entry_array[0]
        else: # Else, the subscribe message is at sd.entry_array[1]
            sd_event_group = sd.entry_array[1]
        # Check that this sd message is a subscribe
        assert sd_event_group.type == 0x06
        # Check that is the expected service_id
        assert sd_event_group.srv_id == instance.service_id
        # Check that is the expected instance_id
        assert sd_event_group.inst_id == instance.instance_id
        # Check that is one of the eventGroupIds
        event_group = [x for x in event_groups if x.group_id == sd_event_group.eventgroup_id]
        assert len(event_group) == 1
        send_subscribe_ack(socket, instance, sd.option_array[0].addr, event_group[0])
        ack_event_groups.add(sd_event_group.eventgroup_id)
        i += 1
    assert ack_event_groups == expected_group_ids

def wait_for_subscribe_ack(socket, instance, event_groups, ignore_cyclic_sd_messages = True):
    """
    Helper function that waits until the adaptive app sends back a Subscribe Ack.
    Should be done after subscribe(...).
    """
    i = 0
    ack_event_groups = set()
    expected_group_ids = set([x.group_id for x in event_groups])
    while i < len(event_groups):
        _, sd = get_sd_message(socket, 30)
        if ignore_cyclic_sd_messages and (sd.entry_array[0].type == 0x01 or sd.entry_array[0].type == 0x00):
            continue
        # Check that this sd message is a subscribe ack
        assert sd.entry_array[0].type == 0x07
        # Check that is the expected service_id
        assert sd.entry_array[0].srv_id == instance.service_id
        # Check that is the expected instance_id
        assert sd.entry_array[0].inst_id == instance.instance_id
        # Check that is one of the eventGroupIds
        event_group = [x for x in event_groups if x.group_id == sd.entry_array[0].eventgroup_id]
        assert len(event_group) == 1
        ack_event_groups.add(sd.entry_array[0].eventgroup_id)
        i += 1
    assert ack_event_groups == expected_group_ids

def wait_for_notification(socket, notification_settings, expected_payload, timeout=5):
    """
    Helper function that waits for a notification sent from the adaptive app.
    """
    raw_message = get_raw_message(socket, timeout)
    sip = SOMEIP(raw_message[:len(SOMEIP())])
    payload = raw_message[len(SOMEIP()):]
    assert sip.srv_id == notification_settings.instance.service_id
    assert sip.sub_id == 1 # EVENT_ID
    assert sip.event_id == notification_settings.event.event_id
    assert sip.session_id == notification_settings.session_id
    assert sip.msg_type == SOMEIP.TYPE_NOTIFICATION
    assert sip.retcode == SOMEIP.RET_E_OK
    assert payload == expected_payload

def wait_for_s2s_notification(socket, notification_settings, expected_payload, timeout=5):
    """
    Helper function that waits for a s2s notification sent from the adaptive app.
    """
    raw_message = get_raw_message(socket, timeout)
    assert raw_message[0] == (notification_settings.instance.service_id >> 8)
    assert raw_message[1] == (notification_settings.instance.service_id & 0xFF)
    assert raw_message[2] == ((notification_settings.event.event_id >> 8) | 0x80)
    assert raw_message[3] == (notification_settings.event.event_id & 0xFF)
    payload_len = len(expected_payload)
    assert raw_message[4] == (payload_len >> 24)
    assert raw_message[5] == ((payload_len >> 16) & 0xFF)
    assert raw_message[6] == ((payload_len >> 8) & 0xFF)
    assert raw_message[7] == (payload_len & 0xFF)
    assert raw_message[8:] == expected_payload

def wait_for_request(socket, request_settings, expected_payload, timeout=5):
    """
    Helper function that waits for a method request from the adaptive app.
    """
    raw_message = get_raw_message(socket, timeout)
    sip = SOMEIP(raw_message[:len(SOMEIP())])
    payload = raw_message[len(SOMEIP()):]
    assert sip.srv_id == request_settings.instance.service_id
    assert sip.sub_id == 0 # METHOD_ID
    assert sip.method_id == request_settings.method.method_id
    assert sip.len == len(payload) + 8 # Payload + header
    assert sip.iface_ver == 1 # Interface version
    assert sip.session_id == request_settings.session_id
    if request_settings.method.method_type.value == "REQUEST":
        assert sip.msg_type == SOMEIP.TYPE_REQUEST
    else:
        assert sip.msg_type == SOMEIP.TYPE_REQUEST_NO_RET
    assert sip.retcode == SOMEIP.RET_E_OK
    assert payload == expected_payload

def wait_for_response(socket, response_settings, expected_payload, expected_msg_type=SOMEIP.TYPE_RESPONSE, expected_retcode=SOMEIP.RET_E_OK, timeout=5):
    """
    Helper function that waits for a method response from the adaptive app.
    """
    raw_message = get_raw_message(socket, timeout)
    sip = SOMEIP(raw_message[:len(SOMEIP())])
    payload = raw_message[len(SOMEIP()):]
    assert sip.srv_id == response_settings.instance.service_id
    assert sip.sub_id == 0 # METHOD_ID
    assert sip.method_id == response_settings.method.method_id
    assert sip.len == len(payload) + 8 # Payload + header
    assert sip.proto_ver == 1 # Protocol Version
    assert sip.iface_ver == 1 # Interface version
    assert sip.session_id == response_settings.session_id
    assert sip.msg_type == expected_msg_type
    if expected_payload is None:
        assert sip.retcode == SOMEIP.RET_E_NOT_OK
    else:
        assert sip.retcode == expected_retcode
        assert payload == expected_payload

def get_secured_payload(dataId, freshness, payload, extended_someip_header = [0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x00]):
    """
    Helper function to create the SecoC message.
     - dataId - byte array with dataId of the event.
     - freshness - byte array with the freshness values.
     - payload - event data.
     - extended_someip_header - someip header part 2. In case of s2s this is missing.
    """
    cmac_key = b64decode(b'TKEMg75KWvyNtOutgSOkKQ==')
    cmac_aes = cmac.CMAC(algorithm=algorithms.AES(cmac_key), backend=default_backend())
    msg = bytes([])
    msg += bytes(dataId)
    msg += bytes(extended_someip_header)
    msg += bytes(payload)
    msg += bytes(freshness)
    cmac_aes.update(msg)
    response = bytes(payload)
    response += bytes(freshness)
    response += cmac_aes.finalize()
    return response
