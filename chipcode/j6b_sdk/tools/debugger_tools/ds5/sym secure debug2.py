import sys
import time
import binascii

from arm_ds.debugger_v1 import Debugger
from arm_ds.debugger_v1 import DebugException
from _pydev_bundle.pydev_log import debug

debugger = Debugger()

ec = debugger.getCurrentExecutionContext()

encryptval = "62d2f34946864832b6a2915571e76be3"

print("memory set APB4_2:0x23255040 32 0x" + binascii.hexlify(binascii.unhexlify(encryptval[0:8])[::-1]))
ec.executeDSCommand("memory set APB4_2:0x23255040 32 0x" + binascii.hexlify(binascii.unhexlify(encryptval[0:8])[::-1]))
ec.executeDSCommand("memory set APB4_2:0x23255044 32 0x" + binascii.hexlify(binascii.unhexlify(encryptval[8:16])[::-1]))
ec.executeDSCommand("memory set APB4_2:0x23255048 32 0x" + binascii.hexlify(binascii.unhexlify(encryptval[16:24])[::-1]))
ec.executeDSCommand("memory set APB4_2:0x2325504c 32 0x" + binascii.hexlify(binascii.unhexlify(encryptval[24:32])[::-1]))

ec.executeDSCommand("memory set APB4_2:0x23255060 32 0x0000012A")
ec.executeDSCommand("memory set APB4_2:0x23255350 32 0x1")