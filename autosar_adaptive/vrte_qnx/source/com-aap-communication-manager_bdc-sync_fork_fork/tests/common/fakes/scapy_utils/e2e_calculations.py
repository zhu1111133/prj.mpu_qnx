############### FAKE ###############
#
# This module is only used for autodoc generation.
# It is necessary to stub the used functions to have a working import chain.
#
############### FAKE ###############

crc_32_table = []

def calculate_crc32(data):
    result = 0xFFFFFFFF
    return result

def get_profile_4m_payload(counter, data_id, message_type_and_result, source_id, payload, insert_error=False):
    length = 16 + len(payload)
    complete_payload  = bytes([length >> 8, length & 0xFF])
    return complete_payload
