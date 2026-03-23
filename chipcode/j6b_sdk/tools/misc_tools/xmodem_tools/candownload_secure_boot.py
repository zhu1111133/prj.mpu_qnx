import ctypes as CT
import time
import sys
import os
import json
import threading
from time import sleep

# Please ensure the tsmaster sdk path is correct and include TSMasterApi.py ...
# sys.path.append(r"C:\Software\TOSUN\TSMaster\Data\SDK\examples\Python\windows")
import TSMasterApi as TS


# ---------- start download msg ----------
Can_DownloadStartMsg = [0x63, 0x61, 0x6e, 0x3e, 0x3e, 0x3e, 0x5c, 0x6e]
# can download start event
Can_DownloadEvent = threading.Event()
# load image path
IMGPATG = "out/j6b/evm"


def format_list(data):
    elements = []
    for item in data:
        if isinstance(item, list):
            elements.append("{" + ", ".join(str(i) for i in item) + "}")
        else:
            elements.append(str(item))
    return ", ".join(elements)


def rpc_transmit_can_async(rpchandle, ACAN):
    arg = (TS.pchar * 1)()
    arg[0] = ACAN
    # RPC system api expects output buffer pointer — SDK wrapper handles it
    return TS.rpc_tsmaster_call_system_api(
        rpchandle,
        b'com.transmit_can_async',
        1,
        1024,
        arg
    )


def rpc_transmit_canfd_async(rpchandle, ACANFD):
    arg = (TS.pchar * 1)()
    arg[0] = ACANFD
    return TS.rpc_tsmaster_call_system_api(
        rpchandle,
        b'com.transmit_canfd_async',
        1,
        1024,
        arg
    )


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


def can_send(rpchandle, channel, canid, data, delay_ms=0.2):
    datalen = len(data)
    framecnt = 0
    print("datalen:", datalen)
    for i in range(0, datalen, 8):
        chunk = data[i:i+8]
        if len(chunk) < 8:
            chunk = chunk + ([0xFF] * (8 - len(chunk)))
        ACAN = TS.TLIBCANFD(
            FIdentifier=canid,
            FFDProperties=0,
            FProperties=0b001,
            FIdxChn=channel,
            FDLC=8,
            FData=(CT.c_ubyte * 64)(*([0]*64))
        )
        for idx, b in enumerate(chunk):
            ACAN.FData[idx] = b
        canfr = get_canfd_frame(ACAN)
        rpc_transmit_can_async(rpchandle, canfr)
        framecnt += 1
        time.sleep(delay_ms / 1000.0)
    print("can_send framecnt:", framecnt)


def canfd_send(rpchandle, channel, canid, data, delay_ms=0.01):
    datalen = len(data)
    framecnt = 0
    print("datalen:", datalen)
    for i in range(0, datalen, 64):
        chunk = data[i:i+64]
        if len(chunk) < 64:
            chunk = chunk + ([0xFF] * (64 - len(chunk)))
        ACANFD = TS.TLIBCANFD(
            FIdentifier=canid,
            FFDProperties=3,
            FProperties=0b001,
            FIdxChn=channel,
            FDLC=15,
            FData=(CT.c_ubyte * 64)(*([0]*64))
        )
        for idx, b in enumerate(chunk):
            ACANFD.FData[idx] = b
        canfr = get_canfd_frame(ACANFD)
        rpc_transmit_canfd_async(rpchandle, canfr)
        framecnt += 1
        if framecnt % 2 == 0:
            time.sleep(delay_ms / 1000.0)
    print("canfd_send framecnt:", framecnt)


def hb_can_send_file(rpchandle, channel, canid, s_file):
    if not os.path.exists(s_file):
        print(f"file: {s_file} not exists")
        return
    with open(s_file, "rb") as f:
        data = list(f.read())
    can_send(rpchandle, channel, canid, data)


def hb_canfd_send_file(rpchandle, channel, canid, s_file):
    if not os.path.exists(s_file):
        print(f"file: {s_file} not exists")
        return
    with open(s_file, "rb") as f:
        data = list(f.read())
    canfd_send(rpchandle, channel, canid, data)


def hb_canfd_send_file_end(rpchandle, channel):
    data = list(range(1, 9))
    canfd_send(rpchandle, channel, 0x100, data)


def hb_get_filename(config_file, image):
    with open(config_file, "r", encoding="utf-8") as f:
        data = json.load(f)
    filename = data["img_data"][image]["file"]
    return filename


def hb_receive_thread(channel=0, batch_size=100):

    while True:
        if Can_DownloadEvent.is_set():
            time.sleep(0.01)
            continue

        buffer_size = CT.c_int32(batch_size)
        buffer = (TS.TLIBCANFD * batch_size)()
        ret = TS.tsfifo_receive_canfd_msgs(
                buffer,
                buffer_size,
                channel,
                False)

        if ret != 0:
            time.sleep(0.005)
            continue

        if buffer_size.value <= 0:
            time.sleep(0.005)
            continue

        for i in range(buffer_size.value):
            frame = buffer[i]
            dlc = int(frame.FDLC)     
            data = [int(frame.FData[j]) for j in range(min(dlc, 64))]

            n = len(Can_DownloadStartMsg)
            if dlc >= n and data[:n] == Can_DownloadStartMsg:
                print("Detected Can_DownloadStartMsg!")
                Can_DownloadEvent.set()
                break

        time.sleep(0.005)

if __name__ == '__main__':
    print("download started")
    if len(sys.argv) < 2:
        print("Usage: python candownload_sbl_boot.py cfg.json")
        sys.exit(1)
    config_file = sys.argv[1]
    if len(sys.argv) >= 3:
        mcu_name = sys.argv[2]
        print(f"MCU Name: {mcu_name}")
    else:
        mcu_name = None

    # init tsmaster
    Appname = b'TSMaster'
    ret = TS.initialize_lib_tsmaster(Appname)
    print("initialize_lib_tsmaster", ret)

    ret = TS.tsapp_add_application(Appname)
    print("tsapp_add_application", ret)

    if TS.tsapp_connect() == 0:
        # enable tsmaster fifo, before receive frame
        r = TS.tsfifo_enable_receive_fifo()
        print("tsfifo_enable_receive_fifo ret:", r)
    else:
        print("tsapp_connect failed")

    namelist = TS.pchar()
    ret = TS.get_active_application_list(namelist)
    print("get_active_application_list", ret)
    APPNameList = namelist.value.decode().split(';')
    print("Tsmaster App list:", APPNameList)

    if not APPNameList or not APPNameList[0]:
        print("Not find TSMaster App")
        exit(0)

    rpchandle = TS.size_t()
    ret = TS.rpc_tsmaster_create_client(
        APPNameList[0].encode(),
        TS.byref(rpchandle)
    )

    ret = TS.rpc_tsmaster_activate_client(rpchandle, True)
    print("rpc_tsmaster_activate_client", ret)
    path = TS.c_char_p()
    TS.rpc_tsmaster_cmd_get_project(rpchandle, path)
    print("Connected to:", APPNameList[0], "Project:", path.value)
    ret = TS.rpc_tsmaster_cmd_start_simulation(rpchandle)
    print("rpc_tsmaster_cmd_start_simulation", ret)
    sleep(1)

    # start can receive thread, ensure receive fifo have been enable
    recv_thread = threading.Thread(
        target=hb_receive_thread,
        args=(0, 100),
        daemon=True
    )
    recv_thread.start()

    try:
        print("Waiting for download start event (stage 1)...")
        Can_DownloadEvent.wait(timeout=30)   # wait timeout 30
        if not Can_DownloadEvent.is_set():
            print("Timeout waiting for device start signal (stage 1).")
        else:
            # clean download flag
            Can_DownloadEvent.clear()
            filename = hb_get_filename(config_file, "cmd_load_hsmfw")
            print("start download:", filename)
            t1 = time.perf_counter()
            hb_can_send_file(
                rpchandle,
                0,
                0x1,
                os.path.join(IMGPATG, filename))
            t2 = time.perf_counter()
            print("download cmd_load_hsmfw cost:", (t2 - t1))
            sleep(1)

        print("Waiting for download start event (stage 2)...")
        Can_DownloadEvent.wait(timeout=30)
        if not Can_DownloadEvent.is_set():
            print("Timeout waiting for device start signal (stage 2).")
        else:
            Can_DownloadEvent.clear()
            filename = hb_get_filename(config_file, "hsmfw_se_pkg")
            print("start download:", filename)
            t1 = time.perf_counter()
            hb_can_send_file(
                rpchandle,
                0,
                0x2,
                os.path.join(IMGPATG, filename))
            t2 = time.perf_counter()
            print("download hsmfw_se_pkg cost:", (t2 - t1))
            sleep(1)

        print("Waiting for download start event (stage 3)...")
        Can_DownloadEvent.wait(timeout=30)
        if not Can_DownloadEvent.is_set():
            print("Timeout waiting for device start signal (stage 3).")
        else:
            Can_DownloadEvent.clear()
            filename = hb_get_filename(config_file, "cmd_exit_hsmfw")
            print("start download:", filename)
            t1 = time.perf_counter()
            hb_can_send_file(
                rpchandle,
                0,
                0x3,
                os.path.join(IMGPATG, filename))
            t2 = time.perf_counter()
            print("download cmd_exit_hsmfw cost:", (t2 - t1))
            sleep(1)

        print("Waiting for download start event (stage 4)...")
        Can_DownloadEvent.wait(timeout=30)
        if not Can_DownloadEvent.is_set():
            print("Timeout waiting for device start signal (stage 4).")
        else:
            Can_DownloadEvent.clear()
            filename = hb_get_filename(config_file, "fpt")
            print("start download: ", filename)
            t1 = time.perf_counter()
            hb_canfd_send_file(
                rpchandle,
                0,
                0x201,
                os.path.join(IMGPATG, filename))
            hb_canfd_send_file_end(rpchandle, 0)
            t2 = time.perf_counter()
            print("download fpt cost:", (t2 - t1))
            sleep(1)

        print("Waiting for download start event (stage 5)...")
        Can_DownloadEvent.wait(timeout=30)
        if not Can_DownloadEvent.is_set():
            print("Timeout waiting for device start signal (stage 5).")
        else:
            Can_DownloadEvent.clear()
            filename = hb_get_filename(config_file, "keyimage")
            print("start download: ", filename)
            t1 = time.perf_counter()
            hb_canfd_send_file(
                rpchandle,
                0,
                0x202,
                os.path.join(IMGPATG, filename))
            hb_canfd_send_file_end(rpchandle, 0)
            t2 = time.perf_counter()
            print("download keyimage cost:", (t2 - t1))
            sleep(1)

        print("Waiting for download start event (stage 6)...")
        Can_DownloadEvent.wait(timeout=30)
        if not Can_DownloadEvent.is_set():
            print("Timeout waiting for device start signal (stage 6).")
        else:
            Can_DownloadEvent.clear()
            filename = hb_get_filename(config_file, "SBL")
            print("start download: ", filename)
            t1 = time.perf_counter()
            hb_canfd_send_file(
                rpchandle,
                0,
                0x203,
                os.path.join(IMGPATG, filename))
            hb_canfd_send_file_end(rpchandle, 0)
            t2 = time.perf_counter()
            print("download SBL cost:", (t2 - t1))
            sleep(1)

        print("Waiting for download start event (stage 7)...")
        Can_DownloadEvent.wait(timeout=30)
        if not Can_DownloadEvent.is_set():
            print("Timeout waiting for device start signal (stage 7).")
        else:
            Can_DownloadEvent.clear()
            filename = hb_get_filename(config_file, "spl")
            print("start download: ", filename)
            t1 = time.perf_counter()
            hb_canfd_send_file(
                rpchandle,
                0,
                0x101,
                os.path.join(IMGPATG, filename))
            hb_canfd_send_file_end(rpchandle, 0)
            t2 = time.perf_counter()
            print("download spl cost:", (t2 - t1))
            sleep(1)

        print("Waiting for download start event (stage 8)...")
        Can_DownloadEvent.wait(timeout=30)
        if not Can_DownloadEvent.is_set():
            print("Timeout waiting for device start signal (stage 8).")
        else:
            Can_DownloadEvent.clear()
            if mcu_name:
                filename = mcu_name
            else:
                filename = hb_get_filename(config_file, "mcu_info")
            print("start download: ", filename)
            t1 = time.perf_counter()
            hb_canfd_send_file(
                rpchandle,
                0,
                0x102,
                os.path.join(IMGPATG, filename))
            hb_canfd_send_file_end(rpchandle, 0)
            t2 = time.perf_counter()
            print("download MCU cost:", (t2 - t1))
            sleep(1)

        print("Waiting for download start event (stage 9)...")
        Can_DownloadEvent.wait(timeout=30)
        if not Can_DownloadEvent.is_set():
            print("Timeout waiting for device start signal (stage 9).")
        else:
            Can_DownloadEvent.clear()
            filename = hb_get_filename(config_file, "acore_dtb")
            print("start download: ", filename)
            t1 = time.perf_counter()
            hb_canfd_send_file(
                rpchandle,
                0,
                0x103,
                os.path.join(IMGPATG, filename))
            hb_canfd_send_file_end(rpchandle, 0)
            t2 = time.perf_counter()
            print("download acore_dtb cost:", (t2 - t1))
            sleep(1)

        print("Waiting for download start event (stage 10)...")
        Can_DownloadEvent.wait(timeout=30)
        if not Can_DownloadEvent.is_set():
            print("Timeout waiting for device start signal (stage 10).")
        else:
            Can_DownloadEvent.clear()
            filename = hb_get_filename(config_file, "acore_bl31")
            print("start download: ", filename)
            t1 = time.perf_counter()
            hb_canfd_send_file(
                rpchandle,
                0,
                0x104,
                os.path.join(IMGPATG, filename))
            hb_canfd_send_file_end(rpchandle, 0)
            t2 = time.perf_counter()
            print("download acore_bl31 cost:", (t2 - t1))
            sleep(1)

        print("Waiting for download start event (stage 11)...")
        Can_DownloadEvent.wait(timeout=30)
        if not Can_DownloadEvent.is_set():
            print("Timeout waiting for device start signal (stage 11).")
        else:
            Can_DownloadEvent.clear()
            filename = hb_get_filename(config_file, "acore_tee")
            print("start download: ", filename)
            t1 = time.perf_counter()
            hb_canfd_send_file(
                rpchandle,
                0,
                0x105,
                os.path.join(IMGPATG, filename))
            hb_canfd_send_file_end(rpchandle, 0)
            t2 = time.perf_counter()
            print("download acore_tee cost:", (t2 - t1))
            sleep(1)

        print("Waiting for download start event (stage 12)...")
        Can_DownloadEvent.wait(timeout=30)
        if not Can_DownloadEvent.is_set():
            print("Timeout waiting for device start signal (stage 12).")
        else:
            Can_DownloadEvent.clear()
            filename = hb_get_filename(config_file, "acore_uboot")
            print("start download: ", filename)
            t1 = time.perf_counter()
            hb_canfd_send_file(
                rpchandle,
                0,
                0x106,
                os.path.join(IMGPATG, filename))
            hb_canfd_send_file_end(rpchandle, 0)
            t2 = time.perf_counter()
            print("download acore_uboot cost:", (t2 - t1))
            sleep(1)

        print("can down load finish")
    except KeyboardInterrupt:
        pass
    finally:
        ret = TS.rpc_tsmaster_cmd_stop_simulation(rpchandle)
        print("rpc_tsmaster_cmd_stop_simulation", ret)
        ret = TS.tsfifo_disable_receive_fifo()
        print("tsfifo_disable_receive_fifo", ret)
        ret = TS.tsapp_disconnect()
        print("tsapp_disconnect", ret)
        ret = TS.finalize_lib_tsmaster()
        print("finalize_lib_tsmaster", ret)
