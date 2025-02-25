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

try:
    parser=argparse.ArgumentParser()
    parser.add_argument("--port", nargs='?', default=13400, type=int, help="default: 13400")
    parser.add_argument("--testerIP", nargs='?', default="192.168.69.100", type=str, help="default: 192.168.211.99")
    parser.add_argument("--targetIP", nargs='?', default="192.168.69.11", type=str, help="default: 192.168.211.100")
    parser.add_argument("--testerAddress", nargs='?', default=0xe80, type=int, help="default: 1895 (0x767)")
    parser.add_argument("--targetAddress", nargs='?', default=0x400, type=int, help="default: 1863 (0x747)")
    parser.add_argument("--route", nargs='?', default=0x00, type=int, help="doip-route default: 0x00")
    parser.add_argument("--verbose", dest="verbose", default=False, action='store_true', help="Verbose output")
    args=parser.parse_args()
    print(args)

    tester=testerBase.TesterBase(args);
    tester.connectWithRoute()
    log_file = open("test.log", "w", encoding="utf-8")
    tester_tx = ['3601ff']
    usd36="36"
    size = 10138
    data=usd36 + 'ff' * size

    T1 = time.perf_counter()
    #
    # tester.sendUds(bytearray.fromhex(data))
    # uds = tester.expectUds()
    # print("Response: " + str(binascii.hexlify(uds.data)))

    msgcout = 10000
    for j in range(1, msgcout):
        tester.sendUds(bytearray.fromhex(data))
        uds = tester.expectUds()
        print(str(j) + "Response: " + str(binascii.hexlify(uds.data)))

    T2 = time.perf_counter()
    print("Cost :%s ms,payload size: %s bytes" % ((T2 - T1) * 1000, size * msgcout))
    for j in range(1, 20):
        print("send 36")
        tester.sendUds(bytearray.fromhex(usd36))
        uds = tester.expectUds()
        print("Response: " + str(binascii.hexlify(uds.data)))

    # for j in range(1,20):
    #
    #     temp = '360000' + 'ff' * 64*1024
    #     temp = '360000'
    #     tester_tx.append(temp)
    #
    # while True:
    #     time.sleep(0.5)
    #     print("---------------------------------------------")
    #     if len(tester_tx) != 0:
    #         inp = tester_tx.pop()
    #     else:
    #         inp = input("Request:")
    #
    #     if inp == "exit":
    #         break
    #     try:
    #         request = "".join(inp)
    #         request = bytearray.fromhex(request)
    #     except:
    #         print(inp + " could not be interpreted. Type 'exit' to exit or bytes in format 22 F1 86 to send a request")
    #         continue
    #
    #     # print("Sent: " + str(binascii.hexlify(request)))
    #
    #     try:
    #
    #         tester.sendUds(bytearray(request))
    #         T1 = time.perf_counter()
    #
    #         uds = tester.expectUds()
    #         T2 = time.perf_counter()
    #
    #         print("Response: " + str(binascii.hexlify(uds.data)))
    #
    #     except:
    #         print("Error during execution of request ")
    #         break
    #     # print("Response: " + str(binascii.hexlify(uds.data)))
    #     print("Cost :%s ms,payload size: %s bytes" % ((T2 - T1) * 1000, len(bytearray(request))))
    #     log_file.write("Cost :%s ms,payload size: %s bytes" % ((T2 - T1) * 1000, len(bytearray(request))))


    tester.disconnect()

    log_file.close()

except Exception as e:
    testerBase.EmitResult("__FATAL__", "Exception:" + str(e))
    traceback.print_exc(file=sys.stdout)
    sys.stdout.flush()
    time.sleep(1)
