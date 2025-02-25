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


tester_tx = ['3601ff']
for i in (1,1024,1024*1024):
    temp = '36' + 'ff'*i
    tester_tx.append(temp)


while(len(tester_tx) > 0):
    tmp = tester_tx.pop()
    request = bytearray.fromhex(tmp)
    print(len(bytearray(request)))