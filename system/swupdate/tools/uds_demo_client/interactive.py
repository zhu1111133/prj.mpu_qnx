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

try:
    parser=argparse.ArgumentParser()
    parser.add_argument("--port", nargs='?', default=13400, type=int, help="default: 13400")
    parser.add_argument("--testerIP", nargs='?', default="172.19.154.73", type=str, help="default: 192.168.211.99")
    parser.add_argument("--targetIP", nargs='?', default="10.161.149.209", type=str, help="default: 192.168.211.100")
    parser.add_argument("--testerAddress", nargs='?', default=0x767, type=int, help="default: 1895 (0x767)")
    parser.add_argument("--targetAddress", nargs='?', default=0x747, type=int, help="default: 1863 (0x747)")
    parser.add_argument("--route", nargs='?', default=0x00, type=int, help="doip-route default: 0x00")
    parser.add_argument("--verbose", dest="verbose", default=False, action='store_true', help="Verbose output")
    args=parser.parse_args()
    print(args)

    tester=testerBase.TesterBase(args);
    tester.connectWithRoute()

    while True:
        inp = input("Request: ")
        if inp == "exit":
            break
        try:
            request = "".join(inp)
            request = bytearray.fromhex(request)
        except:
            print(inp + " could not be interpreted. Type 'exit' to exit or bytes in format 22 F1 86 to send a request")
            continue

        print("Sent: " + str(binascii.hexlify(request)))

        try:
            tester.sendUds(bytearray(request))
            uds = tester.expectUds()
        except:
            print("Error during execution of request " + inp)
            break
        print("Response: " + str(binascii.hexlify(uds.data)))

    tester.disconnect()

except Exception as e:
    testerBase.EmitResult("__FATAL__", "Exception:" + str(e))
    traceback.print_exc(file=sys.stdout)
    sys.stdout.flush()
    time.sleep(1)
