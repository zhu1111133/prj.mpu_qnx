import win32com.client
import pythoncom
import time
import os
import json
import sys
from win32com.client import VARIANT


class constants:
    APP_CAN = 0          # from enum TTSAppChannelType
    APP_LIN = 1          # from enum TTSAppChannelType
    BUS_UNKNOWN_TYPE = 0          # from enum TTSBusToolDeviceType
    TS_TCP_DEVICE = 1          # from enum TTSBusToolDeviceType
    TS_USB_DEVICE = 3          # from enum TTSBusToolDeviceType
    XL_USB_DEVICE = 2          # from enum TTSBusToolDeviceType
    lfdmACKOff = 1          # from enum TTSCANFDControllerMode
    lfdmNormal = 0          # from enum TTSCANFDControllerMode
    lfdmRestricted = 2          # from enum TTSCANFDControllerMode
    lfdtCAN = 0          # from enum TTSCANFDControllerType
    lfdtISOCAN = 1          # from enum TTSCANFDControllerType
    lfdtNonISOCAN = 2          # from enum TTSCANFDControllerType
    LVL_ERROR = 1
    LVL_WARNING = 2
    LVL_OK = 3
    LVL_HINT = 4
    LVL_INFO = 5
    LVL_VERBOSE = 6


APP_NAME = "TSMaster"


Can_DownloadStartMsg = [0x63, 0x61, 0x6e, 0x3e, 0x3e, 0x3e, 0x5c, 0x6e]
Can_DownloadFlag = False


class TSMasterEvents:
    def OnRxCAN(self,
                AIdxChn,
                AIsTx,
                AIsRemote,
                AIsExtended,
                AIsError,
                ADLC,
                AIdentifier,
                ATimeUs,
                ADatas):
        global Can_DownloadFlag
        if not AIsTx:
            if (list(ADatas)[:ADLC] == Can_DownloadStartMsg):
                Can_DownloadFlag = True

    def OnRxCANFD(self,
                  AIdxChn,
                  AIsTx,
                  AIsExtended,
                  AIsError,
                  AIsEDL,
                  AIsBRS,
                  AIsESI,
                  ADLC,
                  AIdentifier,
                  ATimeUs,
                  ADatas):
        global Can_DownloadFlag
        if AIsTx or AIsError:
            return
        if AIsEDL and (AIdxChn == 0):
            if (list(ADatas)[:8] == Can_DownloadStartMsg):
                Can_DownloadFlag = True
        else:
            if (list(ADatas)[:8] == Can_DownloadStartMsg):
                Can_DownloadFlag = True


# can_send 数据固定8字节，不足8字节0xFF补齐
def can_send(app, com, channel, canid, datas):
    time_start = app.get_timestamp() / 1000000.0
    datalen = len(datas)
    framecnt = 0
    print("datalen:", datalen)
    for i in range(0, datalen, 8):
        chunk = datas[i:i+8]
        if len(chunk) < 8:
            chunk = chunk + ([0xFF] * (8 - len(chunk)))
        c = win32com.client.Record("TCAN", app)
        c.FIdxChn = channel
        c.FIsExtendedId = 0
        c.FIsRemote = False
        c.FIdentifier = canid
        c.FDLC = 8
        c.FDatas = VARIANT(pythoncom.VT_ARRAY | pythoncom.VT_I1, list(chunk))
        com.transmit_can_async(c)
        framecnt += 1
    print("can_send framecnt:", framecnt)
    time_end = app.get_timestamp() / 1000000.0
    print("can_send cost", (time_end - time_start))


# canfd_send 数据固定64字节，不足64字节0xFF补齐
def canfd_send(app, com, channel, canid, datas):
    time_start = app.get_timestamp() / 1000000.0
    datalen = len(datas)
    framecnt = 0
    print("datalen:", datalen)
    for i in range(0, datalen, 64):
        chunk = datas[i:i+64]
        if len(chunk) < 64:
            chunk = chunk + ([0xFF] * (64 - len(chunk)))
        cFD = win32com.client.Record("TCANFD", app)
        cFD.FIdxChn = channel
        cFD.FIsExtendedId = 0
        cFD.FIsEDL = True
        cFD.FIsBRS = True
        cFD.FIsESI = False
        cFD.FIdentifier = canid
        cFD.FDLC = 15
        cFD.FDatas = VARIANT(pythoncom.VT_ARRAY | pythoncom.VT_I1, list(chunk))
        com.transmit_canfd_async(cFD)
        framecnt += 1
    print("canfd_send framecnt:", framecnt)
    time_end = app.get_timestamp() / 1000000.0
    print("canfd_send cost", (time_end - time_start))


def hb_can_send_file(app, com, channel, canid, s_file):
    if not os.path.exists(s_file):
        print(f"file: {s_file} not exists")
        return
    with open(s_file, "rb") as f:
        data = list(f.read())
    can_send(app, com, channel, canid, data)


def hb_can_send_file_end(app, com, channel):
    data = list(range(1, 9))
    can_send(app, com, channel, 0x100, data)


def hb_canfd_send_file(app, com, channel, canid, s_file):
    if not os.path.exists(s_file):
        print(f"file: {s_file} not exists")
        return
    with open(s_file, "rb") as f:
        data = list(f.read())
    canfd_send(app, com, channel, canid, data)


def hb_canfd_send_file_end(app, com, channel):
    data = list(range(1, 9))
    canfd_send(app, com, channel, 0x100, data)


def hb_get_filename(config_file, image):
    with open(config_file, "r", encoding="utf-8") as f:
        data = json.load(f)
    filename = data["img_data"][image]["file"]
    return filename


if __name__ == '__main__':
    print("download started")

    if len(sys.argv) < 2:
        print("Usage: python candownload_secure_boot.py cfg.json")
        sys.exit(1)
    config_file = sys.argv[1]
    # retrieve TSMaster application management
    pythoncom.CoInitialize()  # enable multithread
    app = win32com.client.Dispatch("TSMaster.TSApplication")
    com = app.TSCOM()  # win32com.client.Dispatch("TSMaster.TSCOM")
    # set current application name
    app.set_current_application(APP_NAME)
    print("current application is:", app.get_current_application())
    # set CAN channel count to 4
    app.set_can_channel_count(4)
    # read CAN channel count
    print("CAN channel count =", app.get_can_channel_count())
    # map application channel 1 to hw index 0
    r = win32com.client.Record("TTSMapping", app)
    r.FAppName = APP_NAME
    r.FAppChannelIndex = 0
    r.FAppChannelType = constants.APP_CAN
    r.FHWDeviceType = constants.TS_USB_DEVICE
    r.FHWDeviceSubType = 3

    # configure CAN channel baudrates before connection: Arb = 500K, Data = 5M
    app.configure_baudrate_canfd(0,
                                 1000,
                                 5000,
                                 constants.lfdtISOCAN,
                                 constants.lfdmNormal,
                                 True)

    # connect application
    app.log('connecting application...', constants.LVL_HINT)
    app.connect()
    # retrieve application timestamp
    print("Current timestamp(s) is", app.get_timestamp() / 1000000.0)

    win32com.client.WithEvents(com, TSMasterEvents)
    com.enable_event_can(True)
    com.enable_event_canfd(True)
    com.fifo_enable_receive_fifo()

    app.wait(1000)

    while not Can_DownloadFlag:
        pythoncom.PumpWaitingMessages()
        time.sleep(0.1)
    filename = hb_get_filename(config_file, "cmd_load_hsmfw")
    print("start download: ", filename)
    hb_can_send_file(app, com, 0, 0x1, filename)
    Can_DownloadFlag = False
    app.wait(20)

    while not Can_DownloadFlag:
        pythoncom.PumpWaitingMessages()
        time.sleep(0.1)
    filename = hb_get_filename(config_file, "hsmfw_se_pkg")
    print("start download: ", filename)
    hb_can_send_file(app, com, 0, 0x2, filename)
    Can_DownloadFlag = False
    app.wait(20)

    while not Can_DownloadFlag:
        pythoncom.PumpWaitingMessages()
        time.sleep(0.1)
    filename = hb_get_filename(config_file, "cmd_exit_hsmfw")
    print("start download: ", filename)
    hb_can_send_file(app, com, 0, 0x3, filename)
    Can_DownloadFlag = False
    app.wait(20)

    while not Can_DownloadFlag:
        pythoncom.PumpWaitingMessages()
        time.sleep(0.1)
    filename = hb_get_filename(config_file, "fpt")
    print("start download: ", filename)
    hb_canfd_send_file(app, com, 0, 0x201, filename)
    hb_canfd_send_file_end(app, com, 0)
    Can_DownloadFlag = False
    app.wait(20)

    while not Can_DownloadFlag:
        pythoncom.PumpWaitingMessages()
        time.sleep(0.1)
    filename = hb_get_filename(config_file, "keyimage")
    print("start download: ", filename)
    hb_canfd_send_file(app, com, 0, 0x202, filename)
    hb_canfd_send_file_end(app, com, 0)
    Can_DownloadFlag = False
    app.wait(20)

    while not Can_DownloadFlag:
        pythoncom.PumpWaitingMessages()
        time.sleep(0.1)
    filename = hb_get_filename(config_file, "SBL")
    print("start download: ", filename)
    hb_canfd_send_file(app, com, 0, 0x203, filename)
    hb_canfd_send_file_end(app, com, 0)
    Can_DownloadFlag = False
    app.wait(20)

    while not Can_DownloadFlag:
        pythoncom.PumpWaitingMessages()
        time.sleep(0.1)
    filename = hb_get_filename(config_file, "spl")
    print("start download: ", filename)
    hb_canfd_send_file(app, com, 0, 0x101, filename)
    hb_canfd_send_file_end(app, com, 0)
    Can_DownloadFlag = False
    app.wait(20)

    while not Can_DownloadFlag:
        pythoncom.PumpWaitingMessages()
        time.sleep(0.1)
    filename = hb_get_filename(config_file, "MCU")
    print("start download: ", filename)
    hb_canfd_send_file(app, com, 0, 0x102, filename)
    hb_canfd_send_file_end(app, com, 0)
    Can_DownloadFlag = False
    app.wait(20)

    while not Can_DownloadFlag:
        pythoncom.PumpWaitingMessages()
        time.sleep(0.1)
    filename = hb_get_filename(config_file, "acore_dtb")
    print("start download: ", filename)
    hb_canfd_send_file(app, com, 0, 0x103, filename)
    hb_canfd_send_file_end(app, com, 0)
    Can_DownloadFlag = False
    app.wait(20)

    while not Can_DownloadFlag:
        pythoncom.PumpWaitingMessages()
        time.sleep(0.1)
    filename = hb_get_filename(config_file, "acore_bl31")
    print("start download: ", filename)
    hb_canfd_send_file(app, com, 0, 0x104, filename)
    hb_canfd_send_file_end(app, com, 0)
    Can_DownloadFlag = False
    app.wait(20)

    while not Can_DownloadFlag:
        pythoncom.PumpWaitingMessages()
        time.sleep(0.1)
    filename = hb_get_filename(config_file, "acore_tee")
    print("start download: ", filename)
    hb_canfd_send_file(app, com, 0, 0x105, filename)
    hb_canfd_send_file_end(app, com, 0)
    Can_DownloadFlag = False
    app.wait(20)

    while not Can_DownloadFlag:
        pythoncom.PumpWaitingMessages()
        time.sleep(0.1)
    filename = hb_get_filename(config_file, "acore_uboot")
    print("start download: ", filename)
    hb_canfd_send_file(app, com, 0, 0x106, filename)
    hb_canfd_send_file_end(app, com, 0)
    Can_DownloadFlag = False
    app.wait(20)

    # disconnect application
    app.disconnect()
    app.log('closing application...', constants.LVL_INFO)

    app = None
    print("download finalized")

