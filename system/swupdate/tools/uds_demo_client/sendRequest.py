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


try:
    parser=argparse.ArgumentParser()
    parser.add_argument("--port", nargs='?', default=13400, type=int, help="default: 13400")
    parser.add_argument("--testerIP", nargs='?', default="172.17.0.5", type=str, help="default: 172.17.0.5")
    parser.add_argument("--targetIP", nargs='?', default="172.17.0.111", type=str, help="default: 172.17.0.111")
    parser.add_argument("--testerAddress", nargs='?', default=0x767, type=int, help="default: 1895 (0x767)")
    parser.add_argument("--targetAddress", nargs='?', default=0x747, type=int, help="default: 1863 (0x747)")
    parser.add_argument("--route", nargs='?', default=0x00, type=int, help="doip-route default: 0x00")
    parser.add_argument("--verbose", dest="verbose", default=False, action='store_true', help="Verbose output")
    parser.add_argument('bytes', metavar='N', type=str, nargs='+', help='UDS request to send. e.g. 22 D1 00')
    args=parser.parse_args()

    request = "".join(args.bytes)
    request = bytearray.fromhex(request)
    print(str(binascii.hexlify(request)))

    tester=testerBase.TesterBase(args);
    tester.connectWithRoute()
    tester.sendUds(bytearray(request))
    uds = tester.expectUds()
    print(str(binascii.hexlify(uds.data)))
    tester.disconnect()

except Exception as e:
    testerBase.EmitResult("__FATAL__", "Exception:" + str(e))
    traceback.print_exc(file=sys.stdout)
    sys.stdout.flush()
    time.sleep(1)
