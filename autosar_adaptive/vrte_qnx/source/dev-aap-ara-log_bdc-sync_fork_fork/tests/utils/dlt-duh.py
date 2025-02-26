#!/usr/bin/python3
import struct
import sys

# socat -u UNIX-LISTEN:dlt,reuseaddr,fork OPEN:dlt-unix.dump,creat


def main(argv):
    buf = []
    duh_msgs = 0
    valid_msg = True

    with open(argv[1], "rb") as f:
        while True:
            buf = f.read(1) + f.peek()[:3]

            if len(buf) != 4:
                return

            if buf == b"DUH\x01":
                duh_msgs += 1
                f.read(3)
                valid_msg = True
            else:
                if valid_msg:
                    valid_msg = False
                    print(f"warning@{f.tell()}: expected DUH start got {buf}")
                continue

            (duh_mtype,) = struct.unpack("I", f.read(4))

            if duh_mtype == 1:  # DLT_USER_MESSAGE_LOG
                buf = f.read(4)

                HTYP = buf[0]
                UEH = 0 != HTYP & (1 << 0)
                WEID = 0 != HTYP & (1 << 2)
                WSID = 0 != HTYP & (1 << 3)
                WTMS = 0 != HTYP & (1 << 4)
                MCNT = buf[1]
                LEN = struct.unpack(">H", buf[2:4])[0]
                buf += f.read(LEN - 4)

                if not UEH:
                    print(f"#{duh_msgs:03} NLOG: {LEN}:{buf}")
                    continue

                AOFF = 2 + 4 + 4 * WEID + 4 * WSID + 4 * WTMS
                APID = buf[AOFF : AOFF + 4]
                COFF = 6 + 4 + 4 * WEID + 4 * WSID + 4 * WTMS
                CTID = buf[COFF : COFF + 4]
                print(
                    f"#{duh_msgs:03} VLOG: {APID}:{CTID}:{MCNT:03} {LEN}:{buf[COFF+4:]}"
                )
            elif duh_mtype == 2:  # DLT_USER_MESSAGE_REGISTER_APPLICATION
                apid = f.read(4)
                pid, desc_len = struct.unpack("=II", f.read(8))
                desc = f.read(desc_len)
                print(f"#{duh_msgs:03} AREG: {apid} pid={pid} {desc_len}:{desc}")
            elif duh_mtype == 3:  # DLT_USER_MESSAGE_UNREGISTER_APPLICATION
                apid = f.read(4)
                (pid,) = struct.unpack("=I", f.read(4))
                print(f"#{duh_msgs:03} UNRA: {apid} pid={pid}")
            elif duh_mtype == 4:  # DLT_USER_MESSAGE_REGISTER_CONTEXT
                apid = f.read(4)
                ctid = f.read(4)
                lvl_off, lvl, ts, pid, desc_len = struct.unpack("=ibbii", f.read(14))
                desc = f.read(desc_len)
                print(
                    f"#{duh_msgs:03} CREG: {apid}:{ctid} pid={pid} lvl={lvl} lvl_off={lvl_off} {desc_len}:{desc}"
                )
            elif duh_mtype == 5:  # DLT_USER_MESSAGE_UNREGISTER_CONTEXT
                apid = f.read(4)
                ctid = f.read(4)
                (pid,) = struct.unpack("=I", f.read(4))
                print(f"#{duh_msgs:03} UNRC: {apid}:{ctid} pid={pid}")
            elif duh_mtype == 9:  # DLT_USER_MESSAGE_APP_LL_TS
                apid = f.read(4)
                lvl, ts = struct.unpack("=bb", f.read(2))
                print(f"#{duh_msgs:03} LLTS: {apid} lvl={lvl} ts={ts}")
            else:
                print(f"#{duh_msgs:03} DUH : {duh_mtype}")


if __name__ == "__main__":
    main(sys.argv)
