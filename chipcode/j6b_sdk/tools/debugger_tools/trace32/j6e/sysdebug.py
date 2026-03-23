import ctypes  # module for C data types
import enum  # module for C data types
# import os  # module for paths and directories
# import subprocess  # module to create an additional process 
import time  # time module
from Crypto.Cipher import AES


class PracticeInterpreterState(enum.IntEnum):
	UNKNOWN = -1
	NOT_RUNNING = 0
	RUNNING = 1
	DIALOG_OPEN = 2


class MessageLineState(enum.IntEnum):
	ERROR = 2
	ERROR_INFO = 16


def encrypt(hex):
	key = key = bytes.fromhex("00000000000000000000000000000000")
	data = bytes.fromhex(hex)
	cipher = AES.new(key, AES.MODE_ECB)
	cipher_text = cipher.encrypt(data)
	return bytes.hex(cipher_text)


t32api = ctypes.cdll.LoadLibrary(
	'D:/Program Files/trace32/demo/api/capi/dll/t32api64.dll')

T32_DEV = 1

t32api.T32_Config(b"NODE=", b"localhost")
t32api.T32_Config(b"PORT=", b"20000")
t32api.T32_Config(b"PACKLEN=", b"1024")

rc = t32api.T32_Init()
rc = t32api.T32_Attach(T32_DEV)
rc = t32api.T32_Ping()

rc = t32api.T32_Cmd(b"DO sysdebug/sysdebug_part1.cmm")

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

hex_str = message.value.decode()
chunks = [hex_str[i:i+2] for i in range(0, len(hex_str), 2)]
reversed_chunks = chunks[::-1]
reversed_str = ''.join(reversed_chunks)
enc = encrypt(reversed_str)

chunks = [enc[i:i+2] for i in range(0, len(enc), 2)]
reversed_chunks = chunks[::-1]
reversed_str = ''.join(reversed_chunks)

longval = [''] * 4
par = ''

for i in range(0, 4):
	longval[i] = reversed_str[24 - 8 * i: 32 - 8 * i]
	if longval[i][0] >= 'a' and longval[i][0] <= 'f':
		longval[i] = '0'+longval[i]
	par = par + ' "' + longval[i] + '"'

rc = t32api.T32_Cmd(b"DO sysdebug/sysdebug_part2.cmm" + par.encode())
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
