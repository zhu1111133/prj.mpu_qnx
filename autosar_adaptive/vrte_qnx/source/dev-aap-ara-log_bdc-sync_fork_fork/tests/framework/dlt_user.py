#!/usr/bin/env python3
# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

import struct


class DltUserControl:
    def __init__(self, message_type):
        self.mtype = message_type

    def pack(self):
        return b"DUH\x01" + struct.pack("<I", self.mtype)


class DltUserControlSetLogLevel(DltUserControl):
    def __init__(self, lvl):
        super().__init__(6)  # DLT_USER_MESSAGE_LOG_LEVEL
        self.lvl = lvl

    def pack(self, pos=0):
        pkt = super().pack()
        pkt += struct.pack("<b", self.lvl)
        pkt += struct.pack("<b", 0)  # Trace status
        pkt += struct.pack("<I", pos)  # LogContext pos
        return pkt


class DltUserControlSetLogState(DltUserControl):
    def __init__(self, state):
        super().__init__(12)  # DLT_USER_MESSAGE_LOG_STATE
        self.state = state

    def pack(self):
        pkt = super().pack()
        pkt += struct.pack("<b", self.state)
        return pkt


class DltHeader:
    def __init__(self, buffer=b"", fd=None):
        self.buffer = buffer
        if fd:
            # The header base is always 4 bytes. HTYP(1),MCNT(1),LEN(2)
            self.buffer = fd.read(4)
            # The structure of the extended header depends on the HTYP
            self.buffer += fd.read(self.get_pkt_len() - 4)

    def get_type(self):
        return self.buffer[0]

    def get_msg_cnt(self):
        return self.buffer[1]

    def get_pkt_len(self):
        return struct.unpack(">H", self.buffer[2:4])[0]

    def is_extended(self):
        return 0 != self.get_type() & (1 << 0)

    def contains_ecuid(self):
        return self.is_extended() and 0 != self.get_type() & (1 << 2)

    def contains_sid(self):
        return self.is_extended() and 0 != self.get_type() & (1 << 3)

    def contains_tmsp(self):
        return self.is_extended() and 0 != self.get_type & (1 << 4)

    def get_application_id(self):
        offset = 6  # Base header
        offset += 4 * self.contains_ecuid()
        offset += 4 * self.contains_sid()
        offset += 4 * self.contains_sid()
        return self.buffer[offset : offset + 4]

    def get_context_id(self):
        offset = 6  # Base header
        offset += 4 * self.contains_ecuid()
        offset += 4 * self.contains_sid()
        offset += 4 * self.contains_sid()
        offset += 4  # Application ID
        return self.buffer[offset : offset + 4]

    def get_payload(self):
        offset = 6  # Base header
        offset += 4 * self.contains_ecuid()
        offset += 4 * self.contains_sid()
        offset += 4 * self.contains_sid()
        offset += 4  # Application ID
        offset += 4  # Context ID
        return self.buffer[offset:]

    def __str__(self):
        if self.is_extended():
            apid = self.get_application_id()
            ctid = self.get_context_id()
            return f"{apid}:{ctid}:{self.get_msg_cnt():03} {self.get_pkt_len()}:{self.get_payload()}"

        return f"{self.get_pkt_len()}:{self.buffer}"


def check_user_msg_log(f):
    """
    Parse the DLT_USER_MESSAGE_LOG message.

    Returns False if the message is not valid.
    """
    hdr = DltHeader(fd=f)

    if not hdr.is_extended():
        print(f"NLOG: {hdr}")
        return False

    print(f"VLOG: {hdr}")
    return True


def check_data_stream(f, description_match=""):
    buf = []
    description_match_found = False

    while True:
        buf = f.read(4)
        if len(buf) == 0:
            if description_match:
                assert description_match_found
            return True
        if buf != b"DUH\x01":
            return False

        (duh_mtype,) = struct.unpack("I", f.read(4))

        if duh_mtype == 1:  # DLT_USER_MESSAGE_LOG
            if not check_user_msg_log(f):
                return False
        elif duh_mtype == 2:  # DLT_USER_MESSAGE_REGISTER_APPLICATION
            apid = f.read(4)
            pid, desc_len = struct.unpack("=II", f.read(8))
            desc = f.read(desc_len)
            if description_match in desc.decode():
                description_match_found = True
            print(f"AREG: {apid} pid={pid} {desc_len}:{desc}")
        elif duh_mtype == 3:  # DLT_USER_MESSAGE_UNREGISTER_APPLICATION
            apid = f.read(4)
            (pid,) = struct.unpack("=I", f.read(4))
            print(f"UNRA: {apid} pid={pid}")
        elif duh_mtype == 4:  # DLT_USER_MESSAGE_REGISTER_CONTEXT
            apid = f.read(4)
            ctid = f.read(4)
            lvl_off, lvl, ts, pid, desc_len = struct.unpack("=ibbii", f.read(14))
            desc = f.read(desc_len)
            print(
                f"CREG: {apid}:{ctid} pid={pid} lvl={lvl} lvl_off={lvl_off} {desc_len}:{desc}"
            )
        elif duh_mtype == 5:  # DLT_USER_MESSAGE_UNREGISTER_CONTEXT
            apid = f.read(4)
            ctid = f.read(4)
            (pid,) = struct.unpack("=I", f.read(4))
            print(f"UNRC: {apid}:{ctid} pid={pid}")
        elif duh_mtype == 9:  # DLT_USER_MESSAGE_APP_LL_TS
            apid = f.read(4)
            lvl, ts = struct.unpack("=bb", f.read(2))
            print(f"LLTS: {apid} lvl={lvl} ts={ts}")
        else:
            print(f"DUH : {duh_mtype}")
            return False
