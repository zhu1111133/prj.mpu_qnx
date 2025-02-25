#!/usr/bin/python3
import os
import sys
import time
import doip
import doiptypes
import argparse
import traceback
import testerBase
import binascii
import fileinput
import time
import re

def sendMessage_CmdCommon(tester, cmd):
    sendData = bytearray.fromhex(cmd)

    tester.sendUds(bytearray(sendData))
    uds = tester.expectUds()
    print("-> Response: " + str(binascii.hexlify(uds.data)))

def sendMessage_SwitchSesion1002(tester):
    sendMessage_CmdCommon(tester, "1003")
    sendMessage_CmdCommon(tester, "31010203")
    sendMessage_CmdCommon(tester, "1002")
    sendMessage_CmdCommon(tester, "2711")
    sendMessage_CmdCommon(tester, "271201020304050607080910111213141516")

def sendMessage_Cmd38_Specific(tester):
    sendMessage_CmdCommon(tester, "3803001A2F746D702F736C6176655F63616D5F345F6F75745F312E79757600010303")

def sendMessage_Cmd38(tester, filePath, fileSizePaLen, UncompressedFileSize, CompressedFileSize):
    usdSID = "38" # seq -> 1, sid

    workMode = "03" # seq -> 2, work mode
    print ("sid: " + usdSID + ", workMode: " + workMode)

    filePathLen = len(filePath) # seq -> 3.. 4(2byte), eg. n, length of the file path and name
    print ("filePathLen: " + hex(filePathLen))
    # (int to bytes)
    filePathLen = int(filePathLen).to_bytes(length=2, byteorder='big', signed=False)

    # seq -> 5.. filePathLen-1, (length decided by filePathLen), file path and name
    print ("file path: " + filePath)
    filePath = filePath.encode('utf-8')
    filePath = binascii.hexlify(filePath).decode('utf-8')

    dataFormat = "00" # seq -> 5+n(1byte), 00h indicates that the file is not compressed or encrypted
    print ("data format: " + dataFormat)

    #fileSizePaLen = "123456" # seq -> 5+n+1(1byte), Length of the file size parameter, eg. 2k
    print ("file size paramters len: " + fileSizePaLen)

    # seq -> 5+n+2... 5+n+1+k, uncompressed file size
    # seq -> 5+n+2+k ...5+n+1+2k, compressed file size

    sendData = bytearray.fromhex(usdSID + workMode) + filePathLen + bytearray.fromhex(filePath) +\
               bytearray.fromhex(dataFormat + fileSizePaLen + UncompressedFileSize + CompressedFileSize)

    tester.sendUds(bytearray(sendData))
    uds = tester.expectUds()
    print("-> Response: " + str(binascii.hexlify(uds.data)))


def sendMessage_Cmd36(tester, blockNumbers):
    usdSID = "36"
    block_size = 10137 # current send length is 10138 bytes, in future length will be 2MB 
    block_number = 0 # message sequence

    send_byte = 1
    for j in range(0, blockNumbers):
        # msg sequence (int to bytes)
        if( block_number > 0xff):
            block_number = 0 # when block sequence = 0xff, it start from 0

        print ("j: %d" % j, ", block sequence counter: %d" % block_number)
        bseq = int(block_number).to_bytes(length=1, byteorder='big', signed=False)
        if(send_byte > 0xff):
            send_byte = 1
        bsend_byte = int(send_byte).to_bytes(length=1, byteorder='big', signed=False)
        #data = bytearray.fromhex(usdSID) + bseq + bytearray.fromhex(send_byte * block_size)
        data = bytearray.fromhex(usdSID) + bseq + bsend_byte * block_size

        tester.sendUds(bytearray(data))
        uds = tester.expectUds()
        print("-> Response: " + str(binascii.hexlify(uds.data)))
        block_number = block_number + 1
        send_byte = send_byte + 1

def sendMessage_Cmd36_NoBlockId(tester):
  usdSID = "36"
  sendData = bytearray.fromhex(usdSID)
  tester.sendUds(bytearray(sendData))
  uds = tester.expectUds()
  print("-> Response: " + str(binascii.hexlify(uds.data)))

def sendMessage_Cmd36_OnlyBlockId(tester):
  usdSID = "36"
  seqId = "00"
  sendData = bytearray.fromhex(usdSID + seqId)
 
  tester.sendUds(bytearray(sendData))
  uds = tester.expectUds()
  print("-> Response: " + str(binascii.hexlify(uds.data)))


def sendMessage_Cmd37(tester):
    usdSID = "37"
    sendData = bytearray.fromhex(usdSID)
    tester.sendUds(bytearray(sendData))
    uds = tester.expectUds()
    print("-> Response: " + str(binascii.hexlify(uds.data)))

def sendMessage_Cmd37_uncorrectLen(tester):
    usdSID = "3701"
    sendData = bytearray.fromhex(usdSID)
    tester.sendUds(bytearray(sendData))
    uds = tester.expectUds()
    print("-> Response: " + str(binascii.hexlify(uds.data)))


def sendMessage_Cmd2EF184(tester, diagSN):
    # Preparation is required
    # sendMessage_SwitchSesion(tester)

    usdSID = "2EF184" # seq -> 1-3, sid
    year  = "11" # seq -> 4, year
    month = "09" # seq -> 5, month
    day   = "19" # seq -> 6, day
    print ("sid: " + usdSID + ", year: " + year + ",month:" + month + ",day:" + day)

    # seq -> 7.. 22, Serial number of the diagnostic instrument in the format of ASCII characters
    print ("diag serinal number in assic: " + diagSN)
    diagSN = diagSN.encode('utf-8')
    diagSN = binascii.hexlify(diagSN).decode('utf-8')

    sendData = bytearray.fromhex(usdSID + year + month + day)  + bytearray.fromhex(diagSN)

    tester.sendUds(bytearray(sendData))
    uds = tester.expectUds()
    print("-> Response: " + str(binascii.hexlify(uds.data)))

def sendMessage_Cmd22_Common(tester, cmd):
    sid22 = "22"
    print ("sid: 22")
    print ("cmd: " + cmd)
    sendData = bytearray.fromhex(sid22 + cmd)

    tester.sendUds(bytearray(sendData))
    uds = tester.expectUds()
    print("-> Response: " + str(binascii.hexlify(uds.data)))

def sendMessage_Cmd22F184(tester):
    usdSID = "F184"
    sendMessage_Cmd22_Common(tester, usdSID)

def sendMessage_Cmd22F0F1(tester):
    usdSID = "F0F1"
    sendMessage_Cmd22_Common(tester, usdSID)

def sendMessage_Cmd22F0F2(tester):
    usdSID = "F0F2"
    sendMessage_Cmd22_Common(tester, usdSID)

def sendMessage_Cmd22F0F3(tester):
    usdSID = "F0F3"
    sendMessage_Cmd22_Common(tester, usdSID)

def sendMessage_Cmd3101DD02(tester):
    sendMessage_CmdCommon(tester, "3101DD0201020304050607")

def sendMessage_Cmd3101DD03(tester):
    sendMessage_CmdCommon(tester, "3101DD03")

def sendMessage_Cmd3101FF01(tester):
    sendMessage_CmdCommon(tester, "3101FF01")

def sendMessage_Cmd1101(tester):
    sendMessage_CmdCommon(tester, "1101")

def sendMessage_Cmd1060(tester):
    sendMessage_CmdCommon(tester, "1060")

try:
    parser=argparse.ArgumentParser()
    parser.add_argument("--port", nargs='?', default=13400, type=int, help="default: 13400")
    parser.add_argument("--testerIP", nargs='?', default="192.168.69.101", type=str, help="default: 192.168.69.101")
    parser.add_argument("--targetIP", nargs='?', default="192.168.69.11", type=str, help="default: 192.168.69.11")
    parser.add_argument("--testerAddress", nargs='?', default=0xe80, type=int, help="default: 3712 (0xe80)")
    parser.add_argument("--targetAddress", nargs='?', default=0x400, type=int, help="default: 1024 (0x400)")
    parser.add_argument("--route", nargs='?', default=0x00, type=int, help="doip-route default: 0x00")
    parser.add_argument("--verbose", dest="verbose", default=False, action='store_true', help="Verbose output")
    args=parser.parse_args()
    print(args)

    tester=testerBase.TesterBase(args);
    tester.connectWithRoute()
    
    # should always send to server
    sendMessage_SwitchSesion1002(tester)

    #sendMessage_Cmd1060(tester)

    #sendMessage_Cmd2EF184(tester, "OTAFinger_1") #fingerprints 16 bytes

    # sendMessage_Cmd22F0F1(tester)

    # sendMessage_Cmd22F0F2(tester)

    # sendMessage_Cmd22F0F3(tester)

    uncompressedFileSize = "06400000" # bytes 104857600
    compressedFileSize = "06400000" # bytes 104857600
    sendMessage_Cmd38(tester, "/tmp/master_cam_4_out_1.yuv", "04", uncompressedFileSize, compressedFileSize)

    #sendMessage_Cmd38_Specific(tester)
    
    sendMessage_Cmd36(tester, 100)

    sendMessage_Cmd37(tester)

    sendMessage_Cmd37_uncorrectLen(tester)

    #sendMessage_Cmd3101DD02(tester)
    
    # do upgrade, push update.zip update.rsa to /cache/update/bsw/
    #sendMessage_Cmd3101DD03(tester)
    
    #sendMessage_Cmd3101FF01(tester)

    # do ecu reset, exit upgrade process.
    #sendMessage_Cmd1101(tester)
    
    #sendMessage_Cmd36_OnlyBlockId(tester)


except Exception as e:
    testerBase.EmitResult("__FATAL__", "Exception:" + str(e))
    traceback.print_exc(file=sys.stdout)
    sys.stdout.flush()
    time.sleep(1)

finally:
    tester.disconnect()