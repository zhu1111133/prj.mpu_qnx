#!/usr/bin/env python
import json
import types
import sys
import os

if len(sys.argv) != 3:
	print ("Usage sys.argv[0] gpt.conf destname")
	sys.exit(1)

config_file = sys.argv[1]
destname = sys.argv[2]

dl_files = []
start_addr_array = []
size_array = []

json_content = {"debug": "0",
	"delay": "0",
	"boot_enable": "0",
	"kernel_enable": "1",
	"kernel_start": "",
	"serial": [
		{
			"name": "com10",
			"baudrate": "115200"
		}
	],
	"ap_info": [
		{
			"user": "root",
			"passwd": "antslq"
		},
		{
			"name": "com3",
			"baudrate": "115200"
		}
	]
}


def construct_kernel_json_entrys():
	entrys = []
	cnt = 0

	for name in dl_files:
		entry = {}
		
		entry["name"] = name
		entry["address"] = "0x80000"
		entry["method"] = "tftp"
		entry["ipaddr"] = "192.168.1.10"
		entry["serverip"] = "192.168.1.111"
		entry["compress"] = "0"
		entry["emmc"] = "0"
		entry["emmc_addr"] = start_addr_array[cnt]
		entry["emmc_size"] = size_array[cnt]
		entry["ap"] = "0"
		#entry["need_load"] = "0"
		entrys.append(entry)
		cnt = cnt + 1
	json_content["kernel"] = entrys

def construct_boot_json_entrys():
	entrys = []
	cnt = 0

	for name in dl_files:
		entry = {}
		
		if name.find("kernel") >= 0:
			break
		
		entry["name"] = name
		entry["address"] = "0"
		if cnt == 0:
			entry["method"] = "xmodem"
		else:
			entry["method"] = "ymodem"
		entry["compress"] = "0"
		entry["emmc"] = "0"
		
		entrys.append(entry)
		cnt = cnt + 1
	json_content["boot"] = entrys	

with open(config_file, "r") as stream:
	text_lines = stream.readlines()
	for line in text_lines:
		dl_files.append( os.path.basename(line.split(':')[1]) )
		size = int(line.split(':')[-2][0:-1]) - int(line.split(':')[-3][0:-1])
		size_array.append(str(size))
		start_addr_array.append(line.split(':')[-3][0:-1])


with open(destname, "w") as stream:
	construct_boot_json_entrys()
	construct_kernel_json_entrys()
	json.dump(json_content, stream, indent=4)

#with open(destname, "rb") as stream:
#	json_dict = json.loads(stream.read())


