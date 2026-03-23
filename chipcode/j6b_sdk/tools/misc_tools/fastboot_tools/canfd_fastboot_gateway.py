import ctypes as CT
import threading
import time
import sys
import socket
import struct
import argparse
import zlib

# 使用隐式拼接缩短长路径
SDK_PATH = (
    r"C:\Program Files (x86)\TOSUN\TSMaster\Data\SDK"
    r"\examples\Python\windows"
)
if SDK_PATH not in sys.path:
    sys.path.insert(0, SDK_PATH)

try:
    import TSMasterApi as TS
except ImportError:
    # 为了避免没有 SDK 环境时报错直接退出，这里仅打印
    print("Error: TSMasterApi not found. Check SDK_PATH.")

# ----------------- 调试开关 -----------------

DEBUG = False


def dbg(*args, **kwargs):
    """仅在 DEBUG=True 时打印的调试信息"""
    if DEBUG:
        print(*args, **kwargs)


# ----------------- 常量配置 -----------------

CAN_CHANNEL = 0 

# 以太网分片通道：继续用于 ARP / ping / 其它普通以太网业务
CANID_PC2BOARD = 0x321  # 上位机->板端 (full Ethernet)
CANID_BOARD2PC = 0x322  # 板端->上位机 (full Ethernet)

# fastboot UDP 精简通道：仅承载 fastboot UDP payload
CANID_FB_PC2BOARD = 0x331  # 上位机->板端 (fastboot payload)
CANID_FB_BOARD2PC = 0x332  # 板端->上位机 (fastboot payload)

BOARD_IP = "10.106.44.144"
HOST_IP = "10.106.44.145"
BOARD_MAC = b"\x26\xf1\xa2\x7f\x01\x3a"
HOST_MAC = b"\x02\x00\x00\xca\xfd\x02"

FASTBOOT_PORT = 5554
LOCAL_UDP_BIND = ("0.0.0.0", 5554)

CANFD_MAX_PAYLOAD = 64

# 可靠分片协议头：仅首帧携带 12 字节头部
FRAG_HDR_SIZE = 12
FRAG_HDR_VERSION = FRAG_HDR_SIZE
FIRST_DATA_LEN = CANFD_MAX_PAYLOAD - FRAG_HDR_SIZE

FRAG_MAGIC = 0xA5
FLAG_FIRST = 1 << 0
FLAG_LAST = 1 << 1

# fastboot UDP 精简通道最大负载（要和板端保持一致）
FB_MAX_UDP_PAYLOAD = 2048

# fastboot UDP 协议内部 header 长度
FASTBOOT_UDP_HEADER_LEN = 4


# ----------------- fastboot UDP 重传检测工具 -----------------

def parse_fastboot_udp_header(pkt: bytes):
    """
    解析 fastboot UDP 4 字节头: (id, flags, seq)
    - pkt: UDP payload
    - 返回 (id, flags, seq) 或 None
    """
    if len(pkt) < FASTBOOT_UDP_HEADER_LEN:
        return None
    fb_id = pkt[0]
    flags = pkt[1]
    seq = (pkt[2] << 8) | pkt[3]
    return fb_id, flags, seq


# ----------------- 通用 debug hexdump -----------------

def dump_hex(prefix: str, data: bytes):
    if not DEBUG:
        return
    if data is None:
        print(f"{prefix} <None>")
        return
    print(f"{prefix} len={len(data)}")
    for i in range(0, len(data), 16):
        chunk = data[i:i + 16]
        hexs = " ".join(f"{b:02X}" for b in chunk)
        print(f"{prefix} [{i:04X}]: {hexs}")


# ----------------- DLC 映射 -----------------

def dlc_to_len(dlc: int) -> int:
    table = [
        0, 1, 2, 3, 4, 5, 6, 7, 8,
        12, 16, 20, 24, 32, 48, 64
    ]
    dlc = dlc & 0xF
    return table[dlc]


# ----------------- 分片协议状态 -----------------

class ReasmState:
    """
    可靠分片重组状态：
    - 仅首片携带头部
    - 后续分片为纯数据
    - CRC32 校验
    """

    def __init__(self, max_len=1600):
        self.max_len = max_len
        self.reset()

    def reset(self):
        self.in_progress = False
        self.sess_id = 0
        self.expected_len = 0
        self.total_frags = 0
        self.received_frags = 0
        self.written = 0
        self.buf = bytearray(self.max_len)
        self.expected_crc = 0
        self.calc_crc = 0

    def feed(self, data: bytes) -> bytes | None:
        length = len(data)
        if length == 0:
            return None

        # 还没开始重组：期望收到首片
        if not self.in_progress:
            if length < FRAG_HDR_SIZE:
                return None
            if data[0] != FRAG_MAGIC:
                return None

            flags = data[1]
            if not (flags & FLAG_FIRST):
                dbg("[REASM] flags & FLAG_FIRST = 0")
                return None

            sess_id = (data[2] << 8) | data[3]
            total_len = (data[4] << 8) | data[5]
            total_frags = data[6]
            hdr_len = data[7]
            if hdr_len != FRAG_HDR_SIZE:
                dbg(f"[REASM] hdr_len={hdr_len} != {FRAG_HDR_SIZE}")

            if (total_len == 0 or
                    total_len > self.max_len or
                    total_frags == 0):
                dbg(
                    f"[REASM] invalid first frag header "
                    f"total_len={total_len} "
                    f"total_frags={total_frags}"
                )
                return None

            crc = struct.unpack("!I", data[8:12])[0]

            self.reset()
            self.in_progress = True
            self.sess_id = sess_id
            self.expected_len = total_len
            self.total_frags = total_frags
            self.received_frags = 1
            self.expected_crc = crc
            self.calc_crc = 0

            payload = data[FRAG_HDR_SIZE:]
            copy = min(len(payload), total_len)
            self.buf[0:copy] = payload[:copy]
            self.written = copy

            if copy:
                self.calc_crc = zlib.crc32(payload[:copy])

            dbg(
                f"[REASM] first frag sess={sess_id} "
                f"total_len={total_len} "
                f"total_frags={total_frags} "
                f"copy={copy} crc=0x{crc:08X}"
            )

            if ((flags & FLAG_LAST) or
                    self.total_frags == 1 or
                    self.written >= self.expected_len):
                out = bytes(self.buf[:self.written])
                # 校验 CRC
                if self.calc_crc != self.expected_crc:
                    print(
                        f"[REASM] CRC mismatch sess={self.sess_id}: "
                        f"calc=0x{self.calc_crc:08X} "
                        f"expect=0x{self.expected_crc:08X}, drop"
                    )
                    self.reset()
                    return None
                self.reset()
                return out
            return None

        # 处理中：追加后续分片（纯数据）
        if self.received_frags >= self.total_frags:
            dbg("[REASM] frag overflow, reset")
            self.reset()
            return None

        remain = self.expected_len - self.written
        if remain == 0:
            dbg("[REASM] already full, extra data, reset")
            self.reset()
            return None

        copy = min(len(data), remain)
        start = self.written
        self.buf[start:start + copy] = data[:copy]
        self.written += copy
        self.received_frags += 1

        if copy:
            self.calc_crc = zlib.crc32(data[:copy], self.calc_crc)

        dbg(
            f"[REASM] tail frag sess={self.sess_id} "
            f"frag={self.received_frags}/{self.total_frags} "
            f"copy={copy} "
            f"written={self.written}/{self.expected_len}"
        )

        if (self.received_frags >= self.total_frags or
                self.written >= self.expected_len):
            # 收齐
            out = bytes(self.buf[:self.expected_len])
            if self.calc_crc != self.expected_crc:
                print(
                    f"[REASM] CRC mismatch sess={self.sess_id}: "
                    f"calc=0x{self.calc_crc:08X} "
                    f"expect=0x{self.expected_crc:08X}, drop"
                )
                self.reset()
                return None
            self.reset()
            return out
        return None


class FragSender:
    """
    可靠分片发送端：
    - 首帧携带 12 字节头部（含 CRC32）
    - 后续分片为纯数据，提高带宽利用率
    """

    def __init__(self, rpc_handle):
        self.rpc = rpc_handle
        self.sess_id = 0

    def next_sess_id(self):
        self.sess_id = (self.sess_id + 1) & 0xFFFF
        if self.sess_id == 0:
            self.sess_id = 1
        return self.sess_id

    def transmit_canfd_async(self, frame_bytes: bytes):
        arg = (TS.pchar * 1)()
        arg[0] = frame_bytes
        return TS.rpc_tsmaster_call_system_api(
            self.rpc,
            b'com.transmit_canfd_async',
            1,
            1024,
            arg
        )

    def _len_to_dlc(self, length: int) -> int:
        if length <= 8:
            return length
        elif length <= 12:
            return 9
        elif length <= 16:
            return 10
        elif length <= 20:
            return 11
        elif length <= 24:
            return 12
        elif length <= 32:
            return 13
        elif length <= 48:
            return 14
        else:
            return 15

    def _send_canfd_frame(self, can_id: int, payload: bytes):
        dlc = self._len_to_dlc(len(payload))
        data_array = (CT.c_ubyte * 64)()
        for i in range(len(payload)):
            data_array[i] = payload[i]
        for i in range(len(payload), 64):
            data_array[i] = 0

        canfd = TS.TLIBCANFD(
            FIdentifier=can_id,
            FFDProperties=3,
            FProperties=0b001,
            FIdxChn=CAN_CHANNEL,
            FDLC=dlc,
            FData=data_array
        )
        frame_str = get_canfd_frame(canfd)

        # debug: 打印 CANFD 负载
        dump_hex(f"[DBG] TX CAN id=0x{can_id:X}", payload)

        ret = self.transmit_canfd_async(frame_str)
        if ret != 0:
            print("[TX] transmit_canfd_async ret:", ret)

    def send_eth_frame(self, eth_frame: bytes):
        """
        旧通道：完整以太网帧分片发送，继续用于 ARP / ping 等。
        使用可靠分片协议：首帧带 12B 头 + CRC32，后续帧纯数据。
        """
        length = len(eth_frame)
        if length <= 0:
            return

        max_len = 1600
        if length > max_len:
            print(
                f"[TX] eth frame len {length} > {max_len}, "
                f"truncate"
            )
            eth_frame = eth_frame[:max_len]
            length = max_len

        # debug: 打印以太网帧内容
        dump_hex("[DBG] TX ETH", eth_frame)

        if length <= FIRST_DATA_LEN:
            total_frags = 1
        else:
            remaining = length - FIRST_DATA_LEN
            full_tail = remaining // CANFD_MAX_PAYLOAD
            last_len = remaining % CANFD_MAX_PAYLOAD
            # 用括号分行以符合长度限制
            total_frags = (
                1 + full_tail + (1 if last_len > 0 else 0)
            )

        sess_id = self.next_sess_id()

        # CRC32 对完整以太网帧计算
        crc = zlib.crc32(eth_frame) & 0xFFFFFFFF

        # 组首帧
        first = bytearray(CANFD_MAX_PAYLOAD)
        first[0] = FRAG_MAGIC
        flags = FLAG_FIRST
        if total_frags == 1:
            flags |= FLAG_LAST
        first[1] = flags
        first[2] = (sess_id >> 8) & 0xFF
        first[3] = sess_id & 0xFF
        first[4] = (length >> 8) & 0xFF
        first[5] = length & 0xFF
        first[6] = total_frags
        first[7] = FRAG_HDR_VERSION
        first[8:12] = struct.pack("!I", crc)

        copy = min(length, FIRST_DATA_LEN)
        first[FRAG_HDR_SIZE:FRAG_HDR_SIZE + copy] = eth_frame[0:copy]

        dbg(
            f"[TX] ETH first frag sess={sess_id} "
            f"total_len={length} "
            f"total_frags={total_frags} copy={copy} "
            f"crc=0x{crc:08X}"
        )
        self._send_canfd_frame(
            CANID_PC2BOARD,
            bytes(first[:FRAG_HDR_SIZE + copy])
        )

        offset = copy
        remaining = length - copy
        frag_idx = 1
        while remaining > 0:
            copy = min(remaining, CANFD_MAX_PAYLOAD)
            tail = eth_frame[offset:offset + copy]
            dbg(
                f"[TX] ETH tail frag sess={sess_id} "
                f"frag={frag_idx + 1}/{total_frags} copy={copy}"
            )
            self._send_canfd_frame(CANID_PC2BOARD, tail)
            offset += copy
            remaining -= copy
            frag_idx += 1

    def send_fb_payload(self, payload: bytes):
        """
        fastboot 精简通道：仅传输 fastboot UDP payload。
        使用可靠分片协议：首帧带 12B 头 + CRC32，后续帧纯数据。
        """
        length = len(payload)
        if length <= 0:
            return

        if length > FB_MAX_UDP_PAYLOAD:
            print(
                f"[TX] FB payload len {length} > "
                f"{FB_MAX_UDP_PAYLOAD}, truncate"
            )
            payload = payload[:FB_MAX_UDP_PAYLOAD]
            length = FB_MAX_UDP_PAYLOAD

        dump_hex("[DBG] TX FB UDP", payload)

        if length <= FIRST_DATA_LEN:
            total_frags = 1
        else:
            remaining = length - FIRST_DATA_LEN
            full_tail = remaining // CANFD_MAX_PAYLOAD
            last_len = remaining % CANFD_MAX_PAYLOAD
            total_frags = (
                1 + full_tail + (1 if last_len > 0 else 0)
            )

        sess_id = self.next_sess_id()

        crc = zlib.crc32(payload) & 0xFFFFFFFF

        # 组首帧
        first = bytearray(CANFD_MAX_PAYLOAD)
        first[0] = FRAG_MAGIC
        flags = FLAG_FIRST
        if total_frags == 1:
            flags |= FLAG_LAST
        first[1] = flags
        first[2] = (sess_id >> 8) & 0xFF
        first[3] = sess_id & 0xFF
        first[4] = (length >> 8) & 0xFF
        first[5] = length & 0xFF
        first[6] = total_frags
        first[7] = FRAG_HDR_VERSION
        first[8:12] = struct.pack("!I", crc)

        copy = min(length, FIRST_DATA_LEN)
        first[FRAG_HDR_SIZE:FRAG_HDR_SIZE + copy] = payload[0:copy]

        dbg(
            f"[TX] FB first frag sess={sess_id} "
            f"total_len={length} "
            f"total_frags={total_frags} copy={copy} "
            f"crc=0x{crc:08X}"
        )
        self._send_canfd_frame(
            CANID_FB_PC2BOARD,
            bytes(first[:FRAG_HDR_SIZE + copy])
        )

        offset = copy
        remaining = length - copy
        frag_idx = 1
        while remaining > 0:
            copy = min(remaining, CANFD_MAX_PAYLOAD)
            tail = payload[offset:offset + copy]
            dbg(
                f"[TX] FB tail frag sess={sess_id} "
                f"frag={frag_idx + 1}/{total_frags} copy={copy}"
            )
            self._send_canfd_frame(CANID_FB_PC2BOARD, tail)
            offset += copy
            remaining -= copy
            frag_idx += 1


# ----------------- 下载进度统计 -----------------

download_lock = threading.Lock()
download_total_bytes = 0
download_sent_bytes = 0
download_start_ts = 0.0
download_done = True


def download_start(total_bytes: int):
    """检测到 fastboot download:XXXXXXXX 命令时调用"""
    global download_total_bytes, download_sent_bytes
    global download_start_ts, download_done
    with download_lock:
        download_total_bytes = total_bytes
        download_sent_bytes = 0
        download_start_ts = time.time()
        download_done = False
    mb = total_bytes / (1024 * 1024) if total_bytes > 0 else 0.0
    print(
        f"[DL] start fastboot download: "
        f"{total_bytes} bytes ({mb:.2f} MiB)"
    )


def download_add_bytes(n: int):
    """
    在 download 期间，每收到一包文件数据就调用，累加已发送字节数。
    """
    global download_sent_bytes, download_done
    if n <= 0:
        return

    with download_lock:
        if download_total_bytes <= 0 or download_done:
            return

        before = download_sent_bytes
        if before >= download_total_bytes:
            return

        after = before + n
        if after > download_total_bytes:
            after = download_total_bytes
        download_sent_bytes = after

        # 判断是否刚好完成
        if (download_sent_bytes >= download_total_bytes and
                not download_done):
            total = download_total_bytes
            sent = download_sent_bytes
            start_ts = download_start_ts
            elapsed = (
                time.time() - start_ts if start_ts > 0 else 0.0
            )
            if elapsed <= 0:
                mbps = 0.0
            else:
                # sent 字节 -> bit，再除以时间秒数 -> Mbps
                mbps = (sent * 8.0) / elapsed / 1_000_000.0
            print(
                f"[DL] complete: {sent}/{total} bytes (100.0%), "
                f"elapsed {elapsed:.1f}s, avg {mbps:.2f} Mbps"
            )
            download_done = True


def download_snapshot():
    """供统计线程读取当前进度"""
    with download_lock:
        return (
            download_total_bytes,
            download_sent_bytes,
            download_start_ts,
            download_done
        )


def download_progress_thread(interval: float):
    """后台线程，定时打印 download 进度"""
    if interval <= 0:
        interval = 4.0

    prev_sent = 0
    prev_ts = time.time()

    while True:
        time.sleep(interval)
        now = time.time()

        total, sent, start_ts, done = download_snapshot()

        # 无活动 download 或已完成：重置基线，跳过打印
        if done or total <= 0 or start_ts <= 0:
            prev_sent = sent
            prev_ts = now
            continue

        delta_bytes = sent - prev_sent
        delta_time = now - prev_ts

        if delta_time <= 0 or delta_bytes <= 0:
            inst_mbps = 0.0
        else:
            inst_mbps = (
                (delta_bytes * 8.0) / delta_time / 1_000_000.0
            )

        percent = 100.0 * sent / total if total > 0 else 0.0
        if percent > 100.0:
            percent = 100.0

        print(
            f"[DL] progress: {sent}/{total} bytes ({percent:.1f}%), "
            f"{inst_mbps:.2f} Mbps in last {delta_time:.1f}s"
        )

        prev_sent = sent
        prev_ts = now


# ----------------- 辅助函数 -----------------

def format_list(data):
    elements = []
    for item in data:
        if isinstance(item, list):
            elements.append(
                "{" + ", ".join(str(i) for i in item) + "}"
            )
        else:
            elements.append(str(item))
    return ", ".join(elements)


def get_canfd_frame(canfdframe):
    frame = [
        canfdframe.FIdxChn,
        canfdframe.FProperties,
        canfdframe.FDLC,
        canfdframe.FFDProperties,
        canfdframe.FIdentifier,
        0,
        list(canfdframe.FData)
    ]
    return format_list(frame).encode()


# ----------------- 以太网 / ARP / IP / UDP / ICMP -----------------

def mac_bytes(mac_str: str) -> bytes:
    return bytes(int(x, 16) for x in mac_str.split(":"))


def ip_bytes(ip_str: str) -> bytes:
    return socket.inet_aton(ip_str)


def build_eth_frame(
    dst_mac: bytes, src_mac: bytes, ethertype: int, payload: bytes
) -> bytes:
    return (
        dst_mac + src_mac + struct.pack("!H", ethertype) + payload
    )


def build_arp_reply(
    sender_mac: bytes, sender_ip: str,
    target_mac: bytes, target_ip: str
) -> bytes:
    htype = 1
    ptype = 0x0800
    hlen = 6
    plen = 4
    oper = 2
    spa = ip_bytes(sender_ip)
    tpa = ip_bytes(target_ip)

    arp = struct.pack("!HHBBH", htype, ptype, hlen, plen, oper)
    arp += sender_mac
    arp += spa
    arp += target_mac
    arp += tpa
    return build_eth_frame(target_mac, sender_mac, 0x0806, arp)


def parse_arp(frame: bytes):
    if len(frame) < 14 + 28:
        return None
    ethertype = struct.unpack("!H", frame[12:14])[0]
    if ethertype != 0x0806:
        return None
    arp = frame[14:]
    htype, ptype, hlen, plen, oper = struct.unpack(
        "!HHBBH", arp[0:8]
    )
    if (htype != 1 or ptype != 0x0800 or
            hlen != 6 or plen != 4):
        return None
    return {
        "oper": oper,
        "sha": arp[8:14],
        "spa": arp[14:18],
        "tha": arp[18:24],
        "tpa": arp[24:28],
    }


def ip_checksum(header: bytes) -> int:
    if len(header) % 2 == 1:
        header += b'\x00'
    s = 0
    for i in range(0, len(header), 2):
        w = header[i] << 8 | header[i + 1]
        s += w
        s = (s & 0xFFFF) + (s >> 16)
    return (~s) & 0xFFFF


def build_ipv4_udp(
    src_ip: str, dst_ip: str, src_port: int, dst_port: int,
    payload: bytes
) -> bytes:
    # IPv4 头
    ver_ihl = (4 << 4) | 5
    tos = 0
    total_len = 20 + 8 + len(payload)
    identification = 0
    flags_frag = 0
    ttl = 64
    proto = 17  # UDP
    checksum = 0
    saddr = ip_bytes(src_ip)
    daddr = ip_bytes(dst_ip)

    ip_header_fmt = "!BBHHHBBH4s4s"
    ip_header = struct.pack(
        ip_header_fmt,
        ver_ihl, tos, total_len,
        identification, flags_frag,
        ttl, proto, checksum,
        saddr, daddr
    )
    checksum = ip_checksum(ip_header)
    ip_header = struct.pack(
        ip_header_fmt,
        ver_ihl, tos, total_len,
        identification, flags_frag,
        ttl, proto, checksum,
        saddr, daddr
    )

    # UDP 头
    udp_len = 8 + len(payload)
    udp_header = struct.pack(
        "!HHHH", src_port, dst_port, udp_len, 0
    )
    return ip_header + udp_header + payload


def build_ipv4_icmp(
    src_ip: str, dst_ip: str, icmp_payload: bytes
) -> bytes:
    """构造 IPv4 + ICMP 报文：proto = 1"""
    ver_ihl = (4 << 4) | 5
    tos = 0
    total_len = 20 + len(icmp_payload)
    identification = 0
    flags_frag = 0
    ttl = 64
    proto = 1  # ICMP
    checksum = 0
    saddr = ip_bytes(src_ip)
    daddr = ip_bytes(dst_ip)

    fmt = "!BBHHHBBH4s4s"
    ip_header = struct.pack(
        fmt,
        ver_ihl, tos, total_len,
        identification, flags_frag,
        ttl, proto, checksum,
        saddr, daddr
    )
    checksum = ip_checksum(ip_header)
    ip_header = struct.pack(
        fmt,
        ver_ihl, tos, total_len,
        identification, flags_frag,
        ttl, proto, checksum,
        saddr, daddr
    )
    return ip_header + icmp_payload


def parse_ipv4_icmp_echo(frame: bytes):
    """从以太网帧中解析 IPv4 + ICMP Echo Request"""
    if len(frame) < 14 + 20 + 8:
        return None

    ethertype = struct.unpack("!H", frame[12:14])[0]
    if ethertype != 0x0800:
        return None

    ip = frame[14:]
    ver_ihl = ip[0]
    version = ver_ihl >> 4
    ihl = ver_ihl & 0x0F
    if version != 4 or ihl < 5:
        return None
    ip_header_len = ihl * 4
    if len(ip) < ip_header_len + 8:
        return None

    proto = ip[9]
    if proto != 1:  # 1 = ICMP
        return None

    src_ip = socket.inet_ntoa(ip[12:16])
    dst_ip = socket.inet_ntoa(ip[16:20])

    icmp = ip[ip_header_len:]
    if len(icmp) < 8:
        return None

    icmp_type = icmp[0]
    icmp_code = icmp[1]
    # 只处理 Echo Request (type=8, code=0)
    if icmp_type != 8 or icmp_code != 0:
        return None

    return {
        "src_ip": src_ip,
        "dst_ip": dst_ip,
        "icmp_payload": icmp,
    }


def build_icmp_echo_reply(icmp_req: bytes) -> bytes | None:
    """将收到的 ICMP Echo Request 变成 Echo Reply"""
    if len(icmp_req) < 8:
        return None
    icmp = bytearray(icmp_req)
    icmp[0] = 0  # Echo Reply
    # code 通常为 0，可保持不变
    icmp[2] = 0
    icmp[3] = 0
    csum = ip_checksum(bytes(icmp))
    icmp[2] = (csum >> 8) & 0xFF
    icmp[3] = csum & 0xFF
    return bytes(icmp)


def parse_ipv4_udp(frame: bytes):
    if len(frame) < 14 + 20:
        return None
    ethertype = struct.unpack("!H", frame[12:14])[0]
    if ethertype != 0x0800:
        return None
    ip = frame[14:]
    ver_ihl = ip[0]
    version = ver_ihl >> 4
    ihl = ver_ihl & 0x0F
    if version != 4 or ihl < 5:
        return None
    ip_header_len = ihl * 4
    if len(ip) < ip_header_len + 8:
        return None

    proto = ip[9]
    if proto != 17:
        return None

    src_ip = socket.inet_ntoa(ip[12:16])
    dst_ip = socket.inet_ntoa(ip[16:20])

    udp = ip[ip_header_len:]
    src_port, dst_port, udp_len, _ = struct.unpack(
        "!HHHH", udp[0:8]
    )
    payload = udp[8:8 + (udp_len - 8)]
    return {
        "src_ip": src_ip,
        "dst_ip": dst_ip,
        "src_port": src_port,
        "dst_port": dst_port,
        "payload": payload,
    }


# ----------------- 全局状态 -----------------

udp_sock = None
fastboot_client_addr = None
frag_sender: FragSender | None = None

reasm_state = ReasmState(max_len=1600)
fb_reasm_state = ReasmState(max_len=FB_MAX_UDP_PAYLOAD)

fb_tx_last_seq = None
fb_tx_last_id = None
fb_tx_dup_count = 0

fb_rx_last_seq = None
fb_rx_last_id = None
fb_rx_dup_count = 0


# ----------------- CAN FD 收包线程 -----------------

def can_rx_thread():
    global fastboot_client_addr
    global fb_rx_last_seq, fb_rx_last_id, fb_rx_dup_count

    print("[CANRX] thread started")
    while True:
        buffer_size = CT.c_int32(100)
        buffer = (TS.TLIBCANFD * 100)()

        ret = TS.tsfifo_receive_canfd_msgs(
            buffer, buffer_size, CAN_CHANNEL, False
        )
        if ret != 0 or buffer_size.value <= 0:
            time.sleep(0.005)
            continue

        for i in range(buffer_size.value):
            frame = buffer[i]
            can_id = int(frame.FIdentifier)
            dlc = int(frame.FDLC)
            length = dlc_to_len(dlc)
            data = bytes(
                int(frame.FData[j]) for j in range(length)
            )

            # fastboot UDP 精简通道
            if can_id == CANID_FB_BOARD2PC:
                dump_hex(f"[DBG] RX FB CAN id=0x{can_id:X}", data)
                fb_payload = fb_reasm_state.feed(data)
                if fb_payload is None:
                    continue

                dump_hex("[DBG] RX FB UDP", fb_payload)

                # fastboot UDP 重传检测
                hdr = parse_fastboot_udp_header(fb_payload)
                if hdr is not None:
                    fb_id, fb_flags, fb_seq = hdr
                    if (fb_rx_last_seq is not None and
                            fb_seq == fb_rx_last_seq and
                            fb_id == fb_rx_last_id):
                        fb_rx_dup_count += 1
                        print(
                            f"[FB-RETX board->host] dup seq={fb_seq} "
                            f"id=0x{fb_id:02X} flags=0x{fb_flags:02X} "
                            f"count={fb_rx_dup_count}"
                        )
                    else:
                        fb_rx_last_seq = fb_seq
                        fb_rx_last_id = fb_id
                        fb_rx_dup_count = 0

                if fastboot_client_addr is not None:
                    dbg(
                        f"[CANRX] FB UDP to fastboot "
                        f"len={len(fb_payload)}, "
                        f"dst={fastboot_client_addr}"
                    )
                    try:
                        udp_sock.sendto(
                            fb_payload, fastboot_client_addr
                        )
                    except OSError as e:
                        if e.winerror == 10054:
                            print(
                                f"[CANRX] Client "
                                f"{fastboot_client_addr} gone "
                                "(10054), ignored."
                            )
                        else:
                            print(f"[CANRX] UDP sendto error: {e}")
                else:
                    print(
                        "[CANRX] fastboot_client_addr is None, "
                        "drop FB UDP"
                    )
                continue

            # 以太网分片通道
            if can_id != CANID_BOARD2PC:
                dbg(f"[CANRX] ignore frame id=0x{can_id:X}")
                continue

            dump_hex(f"[DBG] RX CAN id=0x{can_id:X}", data)

            eth_frame = reasm_state.feed(data)
            if eth_frame is None:
                continue

            dump_hex("[DBG] RX ETH", eth_frame)

            if len(eth_frame) < 14:
                continue
            ethertype = struct.unpack("!H", eth_frame[12:14])[0]

            # 1) ARP 处理
            if ethertype == 0x0806:
                arp = parse_arp(eth_frame)
                if not arp:
                    continue
                if (arp["oper"] == 1 and
                        socket.inet_ntoa(arp["tpa"]) == HOST_IP):
                    print("[CANRX] ARP who-has HOST_IP, reply")
                    reply = build_arp_reply(
                        sender_mac=HOST_MAC,
                        sender_ip=HOST_IP,
                        target_mac=arp["sha"],
                        target_ip=socket.inet_ntoa(arp["spa"])
                    )
                    frag_sender.send_eth_frame(reply)

            # 2) IPv4：先尝试 ICMP，再处理 UDP
            elif ethertype == 0x0800:
                # 2.1 ICMP Echo（ping）
                icmp_info = parse_ipv4_icmp_echo(eth_frame)
                if (icmp_info and
                        icmp_info["dst_ip"] == HOST_IP):
                    dbg(
                        f"[CANRX] ICMP echo from "
                        f"{icmp_info['src_ip']} to "
                        f"{icmp_info['dst_ip']}, "
                        f"len={len(icmp_info['icmp_payload'])}"
                    )
                    dump_hex(
                        "[DBG] ICMP REQ",
                        icmp_info["icmp_payload"]
                    )

                    icmp_reply = build_icmp_echo_reply(
                        icmp_info["icmp_payload"]
                    )
                    if icmp_reply is not None:
                        ipv4 = build_ipv4_icmp(
                            src_ip=HOST_IP,
                            dst_ip=icmp_info["src_ip"],
                            icmp_payload=icmp_reply
                        )
                        dst_mac = eth_frame[6:12]
                        eth_reply = build_eth_frame(
                            dst_mac=dst_mac,
                            src_mac=HOST_MAC,
                            ethertype=0x0800,
                            payload=ipv4
                        )
                        dump_hex("[DBG] ICMP REPLY ETH", eth_reply)
                        frag_sender.send_eth_frame(eth_reply)
                    else:
                        print(
                            "[CANRX] build_icmp_echo_reply failed"
                        )
                    continue

                # 2.2 兼容旧通道上的 fastboot UDP
                udp_info = parse_ipv4_udp(eth_frame)
                if not udp_info:
                    continue

                if not (udp_info["src_ip"] == BOARD_IP and
                        udp_info["src_port"] == FASTBOOT_PORT):
                    continue

                if fastboot_client_addr is not None:
                    dbg(
                        f"[CANRX] UDP (legacy) to fastboot "
                        f"len={len(udp_info['payload'])}, "
                        f"dst={fastboot_client_addr}"
                    )
                    try:
                        udp_sock.sendto(
                            udp_info["payload"],
                            fastboot_client_addr
                        )
                    except OSError as e:
                        if e.winerror == 10054:
                            print(
                                f"[CANRX] Client "
                                f"{fastboot_client_addr} gone "
                                "(10054), ignored."
                            )
                        else:
                            print(f"[CANRX] UDP sendto error: {e}")
                else:
                    print(
                        "[CANRX] fastboot_client_addr is None, drop"
                    )


# ----------------- UDP 收包线程 -----------------

def udp_rx_thread():
    global fastboot_client_addr
    global fb_tx_last_seq, fb_tx_last_id, fb_tx_dup_count

    print(f"[UDPRX] listening on {LOCAL_UDP_BIND}")
    last_client = None
    while True:
        try:
            data, addr = udp_sock.recvfrom(4096)
        except OSError as e:
            if e.winerror == 10054:
                if DEBUG:
                    print(
                        "[UDPRX] Ignored WinError 10054 "
                        "(client disconnected)"
                    )
                continue
            else:
                print(f"[UDPRX] Unexpected UDP error: {e}")
                time.sleep(0.1)
                continue
        except Exception as e:
            print(f"[UDPRX] General error: {e}")
            time.sleep(0.1)
            continue

        hdr = parse_fastboot_udp_header(data)
        if hdr is not None:
            fb_id, fb_flags, fb_seq = hdr
            if (fb_tx_last_seq is not None and
                    fb_seq == fb_tx_last_seq and
                    fb_id == fb_tx_last_id):
                fb_tx_dup_count += 1
                print(
                    f"[FB-RETX host->board] dup seq={fb_seq} "
                    f"id=0x{fb_id:02X} flags=0x{fb_flags:02X} "
                    f"count={fb_tx_dup_count}"
                )
            else:
                fb_tx_last_seq = fb_seq
                fb_tx_last_id = fb_id
                fb_tx_dup_count = 0

        if addr != last_client:
            fastboot_client_addr = addr
            last_client = addr
            print(f"[UDPRX] new fastboot client {addr}")
        else:
            dbg(f"[UDPRX] from {addr}, len={len(data)}")

        is_download_cmd = False
        idx = data.find(b"download:")
        if (idx >= FASTBOOT_UDP_HEADER_LEN and
                idx + 9 + 8 <= len(data)):
            size_hex = data[idx + 9:idx + 17]
            if all((48 <= c <= 57) or (97 <= c <= 102) or
                   (65 <= c <= 70) for c in size_hex):
                try:
                    size = int(size_hex.decode("ascii"), 16)
                except Exception:
                    size = -1
                if size > 0:
                    download_start(size)
                    is_download_cmd = True

        if not is_download_cmd:
            payload_len = len(data) - FASTBOOT_UDP_HEADER_LEN
            if payload_len < 0:
                payload_len = 0
            download_add_bytes(payload_len)

        frag_sender.send_fb_payload(data)


# ----------------- TSMaster 初始化 -----------------

def init_tsmaster():
    Appname = b"TSMaster"

    ret = TS.initialize_lib_tsmaster(Appname)
    print("initialize_lib_tsmaster:", ret)

    ret = TS.tsapp_add_application(Appname)
    print("tsapp_add_application:", ret)

    if TS.tsapp_connect() != 0:
        print("tsapp_connect failed")
        TS.finalize_lib_tsmaster()
        return None

    ret = TS.tsfifo_enable_receive_fifo()
    print("tsfifo_enable_receive_fifo:", ret)

    namelist = TS.pchar()
    ret = TS.get_active_application_list(namelist)
    print("get_active_application_list:", ret)
    app_list = namelist.value.decode().split(";")
    print("TSMaster App list:", app_list)

    if not app_list or not app_list[0]:
        print("No TSMaster App found")
        TS.tsfifo_disable_receive_fifo()
        TS.tsapp_disconnect()
        TS.finalize_lib_tsmaster()
        return None

    server_name = app_list[0]
    print("Use server:", server_name)

    rpchandle = TS.size_t()
    TS.rpc_tsmaster_create_client(
        server_name.encode(), TS.byref(rpchandle)
    )

    ret = TS.rpc_tsmaster_activate_client(rpchandle, True)
    print("rpc_tsmaster_activate_client:", ret)

    path = TS.c_char_p()
    TS.rpc_tsmaster_cmd_get_project(rpchandle, path)
    print("Connected Project:", path.value)

    ret = TS.rpc_tsmaster_cmd_start_simulation(rpchandle)
    print("rpc_tsmaster_cmd_start_simulation:", ret)
    time.sleep(1)

    return rpchandle


def main():
    global udp_sock, frag_sender, DEBUG

    parser = argparse.ArgumentParser()
    parser.add_argument(
        "--debug",
        action="store_true",
        help="enable verbose debug output",
    )
    parser.add_argument(
        "--progress-interval",
        type=float,
        default=4.0,
        help="download progress print interval (default: 4.0)",
    )
    args = parser.parse_args()
    DEBUG = args.debug
    if DEBUG:
        print("[MAIN] DEBUG mode enabled")

    rpchandle = init_tsmaster()
    if rpchandle is None:
        return

    frag_sender = FragSender(rpchandle)

    udp_sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    udp_sock.bind(LOCAL_UDP_BIND)

    print(
        f"[MAIN] UDP bound at {LOCAL_UDP_BIND}, "
        f"use 'fastboot udp:127.0.0.1:{LOCAL_UDP_BIND[1]}'"
    )

    t_can = threading.Thread(target=can_rx_thread, daemon=True)
    t_can.start()
    t_udp = threading.Thread(target=udp_rx_thread, daemon=True)
    t_udp.start()
    t_stat = threading.Thread(
        target=download_progress_thread,
        args=(args.progress_interval,),
        daemon=True,
    )
    t_stat.start()

    try:
        while True:
            time.sleep(1)
    except KeyboardInterrupt:
        print("KeyboardInterrupt, stopping...")

    ret = TS.rpc_tsmaster_cmd_stop_simulation(rpchandle)
    print("rpc_tsmaster_cmd_stop_simulation:", ret)

    ret = TS.tsfifo_disable_receive_fifo()
    print("tsfifo_disable_receive_fifo:", ret)

    ret = TS.tsapp_disconnect()
    print("tsapp_disconnect:", ret)

    ret = TS.finalize_lib_tsmaster()
    print("finalize_lib_tsmaster:", ret)


if __name__ == "__main__":
    main()
