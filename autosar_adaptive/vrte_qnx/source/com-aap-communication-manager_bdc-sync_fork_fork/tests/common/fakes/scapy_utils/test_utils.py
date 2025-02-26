############### FAKE ###############
#
# This module is only used for autodoc generation.
# It is necessary to stub the used functions to have a working import chain.
#
############### FAKE ###############

from scapy.contrib.automotive.someip import *
from test_classes import *

def get_sd_message(socket, timeout = 120):
    raw_response = socket.recv(MAX_UDP_SIZE)
    sip = SOMEIP(raw_response[:len(SOMEIP())])
    sd = SD(raw_response[len(SOMEIP()):])
    return sip, sd

def get_raw_message(socket, timeout = 120):
    raw_response = socket.recv(MAX_UDP_SIZE)
    return raw_response

def offer_service(socket, instance, src_ip, ttl = 30):
    pass

def stop_offer_service(socket, instance, src_ip):
    pass

def find_service(socket, instance, wildcard = False):
    pass

def subscribe(socket, instance, ips, event_groups):
    pass

def send_subscribe_ack(socket, instance, dst_ip, event_group):
    pass

def send_notification(socket, notification_settings, payload):
    pass

def send_s2s_notification(socket, notification_settings, payload):
    pass

def send_request(socket, request_settings, payload):
    pass

def send_response(socket, response_settings, payload):
    pass

def wait_for_find_service(socket, instance, ignore_offer_service = True):
    pass

def wait_for_offer_service(socket, instance, ignore_stop_find_service = True):
    pass

def wait_for_stop_offer_service(socket, instance, ignore_stop_find_service = True):
    pass

def wait_for_subscribes(socket, instance, event_groups, ignore_cyclic_sd_messages = True):
    pass

def wait_for_subscribe_ack(socket, instance, event_groups, ignore_cyclic_sd_messages = True):
    pass

def wait_for_notification(socket, notification_settings, expected_payload, timeout=5):
    pass

def wait_for_s2s_notification(socket, notification_settings, expected_payload, timeout=5):
    pass

def wait_for_request(socket, request_settings, expected_payload, timeout=5):
    pass

def wait_for_response(socket, response_settings, expected_payload, timeout=5):
    pass

def get_secured_payload(dataId, freshness, payload, extended_someip_header = [0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x00]):
    response = bytes(payload)
    return response
