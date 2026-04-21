import ctypes  # module for C data types
import enum  # module for C data types
# import os  # module for paths and directories
# import subprocess  # module to create an additional process 
import time  # time module
from Crypto.Hash import SHA256
from Crypto.PublicKey import ECC
from Crypto.Signature import DSS


class PracticeInterpreterState(enum.IntEnum):
	UNKNOWN = -1
	NOT_RUNNING = 0
	RUNNING = 1
	DIALOG_OPEN = 2


class MessageLineState(enum.IntEnum):
	ERROR = 2
	ERROR_INFO = 16


def secure_debug_sign(nonce):
	h = SHA256.new(bytes.fromhex(nonce))

	with open("asydebug/ec_user.key", "rt") as f:
		mykey = ECC.import_key(f.read())

	signer = DSS.new(mykey, 'fips-186-3', 'der')
	signature = signer.sign(h)

	return signature


t32api = ctypes.cdll.LoadLibrary(
	'D:/Program Files/trace32/demo/api/capi/dll/t32api64.dll')

T32_DEV = 1

t32api.T32_Config(b"NODE=", b"localhost")
t32api.T32_Config(b"PORT=", b"20000")
t32api.T32_Config(b"PACKLEN=", b"1024")

rc = t32api.T32_Init()
rc = t32api.T32_Attach(T32_DEV)
rc = t32api.T32_Ping()

rc = t32api.T32_Cmd(b"DO asydebug/asydebug_part1.cmm")

state = ctypes.c_int(PracticeInterpreterState.UNKNOWN)
rc = 0
count = 0
while rc == 0 and not state.value == PracticeInterpreterState.NOT_RUNNING \
	and count < 5:
	rc = t32api.T32_GetPracticeState(ctypes.byref(state))
	time.sleep(1)
	count = count + 1

status = ctypes.c_uint16(-1)
message = ctypes.create_string_buffer(256)
rc = t32api.T32_GetMessage(ctypes.byref(message), ctypes.byref(status))
if rc == 0 and not status.value == MessageLineState.ERROR \
	and not status.value == MessageLineState.ERROR_INFO:
	print(message.value)

sram_addr = message.value[0:8]
hex_str = message.value[9:].decode()
chunks = [hex_str[i:i+2] for i in range(0, len(hex_str), 2)]
reversed_chunks = chunks[::-1]
reversed_str = ''.join(reversed_chunks)

signature = secure_debug_sign(reversed_str)

print("aa")

with open('asydebug/trans.bin', 'wb') as file:
	if (4 + signature[3] - 32 > 4):
		start = 4 + signature[3] - 32
	else:
		start = 4
	file.write(signature[start: 4 + signature[3]])
	tmp = 5 + signature[3]
	if (tmp + 1 + signature[tmp] - 32 > tmp + 1):
		start = tmp + 1 + signature[tmp] - 32
	else:
		start = tmp + 1
	file.write(signature[start: tmp + 1 + signature[tmp]])

print("aa")

rc = t32api.T32_Cmd(b"DO asydebug/asydebug_part2.cmm"+b' "' + sram_addr + b'"')
state = ctypes.c_int(PracticeInterpreterState.UNKNOWN)
rc = 0
count = 0
while rc == 0 and not state.value == PracticeInterpreterState.NOT_RUNNING \
	and count < 5:
	rc = t32api.T32_GetPracticeState(ctypes.byref(state))
	time.sleep(1)
	count = count + 1

status = ctypes.c_uint16(-1)
message = ctypes.create_string_buffer(256)
rc = t32api.T32_GetMessage(ctypes.byref(message), ctypes.byref(status))
if rc == 0 and not status.value == MessageLineState.ERROR \
	and not status.value == MessageLineState.ERROR_INFO:
	print(message.value)

rc = t32api.T32_Exit()