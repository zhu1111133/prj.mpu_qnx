import sys
import time
import binascii

from arm_ds.debugger_v1 import Debugger
from arm_ds.debugger_v1 import DebugException
from _pydev_bundle.pydev_log import debug

debugger = Debugger()

ec = debugger.getCurrentExecutionContext()
# ec.getExecutionService().stop()
# ec.getExecutionService().waitForStop()
# ec = debugger.getCurrentExecutionContext()

ec.executeDSCommand("memory set APB4_2:0x23255060 32 0x00000228")
ec.executeDSCommand("memory set APB4_2:0x23255350 32 0x1")

# ec.getExecutionService().resume()

time.sleep(1)

# ec.getExecutionService().stop()

ec.executeDSCommand("memory set APB4_2:0x23255060 32 0x00000128")
ec.executeDSCommand("memory set APB4_2:0x23255350 32 0x1")

# ec.getExecutionService().resume()

time.sleep(1)

# ec.getExecutionService().stop()

nonce = binascii.hexlify(binascii.unhexlify(ec.executeDSCommand("x /wx APB4_2:0x23255050")[22:30])[::-1])
nonce = nonce + binascii.hexlify(binascii.unhexlify(ec.executeDSCommand("x /wx APB4_2:0x23255054")[22:30])[::-1])
nonce = nonce + binascii.hexlify(binascii.unhexlify(ec.executeDSCommand("x /wx APB4_2:0x23255058")[22:30])[::-1])
nonce = nonce + binascii.hexlify(binascii.unhexlify(ec.executeDSCommand("x /wx APB4_2:0x2325505c")[22:30])[::-1])
print nonce

#nonce = (nonce << 32) + int(ec.executeDSCommand("x /wx APB4_2:0x23255058")[22:30],16)
#nonce = (nonce << 32) + int(ec.executeDSCommand("x /wx APB4_2:0x23255054")[22:30],16)
#nonce = (nonce << 32) + int(ec.executeDSCommand("x /wx APB4_2:0x23255050")[22:30],16)
#byte_string = struct.pack('>Q', nonce)
#print byte_string[::-1]
# print ec.getMemoryService().read(0x23255050, 16)

# calculate sym
# write in ans

#key = 0x00000000000000000000000000000000
#key = key.to_bytes(16, 'little')

#backend = default_backend()
#cipher = Cipher(algorithms.AES(key), modes.ECB(), backend=backend)
#encryptor = cipher.encryptor()
#ciphertext = encryptor.update(bytes.hex(nonce.to_bytes(16, 'little'))) + encryptor.finalize()

#print ciphertext

#ec.executeDSCommand("memory set APB4_2:0x23255060 32 0x0000012A")
#ec.executeDSCommand("memory set APB4_2:0x23255350 32 0x1")


