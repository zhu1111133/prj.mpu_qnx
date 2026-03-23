#!/usr/bin/env python3
# -*- coding=utf-8 -*-
# Copyright: Horizon Robotic
# Function: This scripts is used to build ddrc image

import argparse
import subprocess
import os
import shutil

BOARD: str	# board, eda, qemu
CHIP: str	# j6e, j6p
PLAT: str	# a78, r52
TARGET : str
TARGET_DEFCONFIG: str
VERBS : int = 0
OUTPUT_DIR: str
# file name about output image
SRC_TOP_PATH = ""
BUILD_SH_PATH = "build/sigi/sigi_build.sh"
EXCUTE_PATH = ""
# abs path of ddrc img
DDRC_IMG_PATH = ""
COMBINE = 1

def mk_defconfig(defconfig, verbs, output):
	res = subprocess.call(["make", defconfig, f'V={verbs}', f'O="{output}"'])
	if res:
		print(f'{defconfig} mk defconfig failed')
		exit(1)

def gen_config(defconfig, verbs, output, force_regenerate):
	if not force_regenerate:
		if os.path.exists(os.path.join(output, ".config")):
			return
	mk_defconfig(defconfig, verbs, output)


def mk_img(defconfig, verbs, output):
	res = subprocess.call([os.path.join(SRC_TOP_PATH, BUILD_SH_PATH), output, str(verbs), DDRC_IMG_PATH, str(COMBINE)])
	if res:
		print(f'{defconfig} mk img failed')
		exit(1)

def check_output_dir(output:str, rebuild:int):
	if not os.path.exists(output):
		os.makedirs(output)
	else:
		if rebuild:
			shutil.rmtree(output)
			os.makedirs(output)

def str2bool(v):
	if isinstance(v, bool):
		return v
	if v.lower() in ('yes', 'true', 't', 'y', '1'):
		return True
	elif v.lower() in ('no', 'false', 'f', 'n', '0'):
		return False
	else:
		raise argparse.ArgumentTypeError('Boolean value expected.')

def str2num(v):
	bool_val = str2bool(v)
	if isinstance(bool_val, bool):
		if bool_val:
			return 1
		else:
			return 0
	else:
		raise argparse.ArgumentTypeError('Boolean value expected.')

def findAllDefconfig(base):
    for root, ds, fs in os.walk(base):
        for f in fs:
            if f.endswith('_defconfig'):
                yield f

def save_config(target:str):
	defconfig_list = findAllDefconfig("configs")
	if target == 'all':
		for defconfig in defconfig_list:
			save_config(defconfig.replace("_defconfig", ""))
		return

	target_defconfig = target + "_defconfig"
	if not target_defconfig in defconfig_list:
		print(f"{target_defconfig} not valid")
		exit(1)

	if not os.path.exists("tmp"):
		os.makedirs("tmp")

	mk_defconfig(target_defconfig, VERBS, "tmp")
	shutil.move(os.path.join("tmp", ".config"), os.path.join("configs", target_defconfig))

	shutil.rmtree("tmp")
	return


if __name__ == "__main__":
	parser = argparse.ArgumentParser()
	parser.add_argument("target", type=str, help="which config to make")
	parser.add_argument('--re_config', type=str2bool, nargs='?',
                        const=True, default=False,
                        help="Reconfig & rebuild")
	parser.add_argument('--re_build', type=str2bool, nargs='?',
                        const=True, default=False,
                        help="Delete out dir & rebuild")
	parser.add_argument('--save_config', type=str2bool, nargs='?',
                        const=True, default=False,
                        help="save config to configs dir")
	parser.add_argument('--verbs', type=str2num, nargs='?',
                        const=1, default=0,
                        help="print make info")
	parser.add_argument("--out", "-o", type=str, help="output file dir",  default="")
	parser.add_argument("--all", "-a", type=str2num, nargs='?',
                        const=True, default=1,
                        help="whether combine ddrc & ddrp to ddr.bin")
	parser.add_argument("--ddrc", type=str, help="specific ddrc img path",  default="")
	args = parser.parse_args()

	COMBINE = args.all
	SRC_TOP_PATH = os.path.split(os.path.realpath(__file__))[0]
	EXCUTE_PATH = os.getcwd()
	USER_OUT_DIR = args.out
	if USER_OUT_DIR == "":
		OUTPUT_DIR = os.path.abspath(os.path.join(SRC_TOP_PATH, "out"))
	else:
		OUTPUT_DIR = os.path.abspath(USER_OUT_DIR)

	target:str = args.target
	VERBS = args.verbs

	if args.save_config:
		save_config(target)
		exit(0)


	TARGET = target
	BOARD = target.split('_')[0]
	CHIP = target.split('_')[1]
	PLAT = target.split('_')[2]
	TARGET_DEFCONFIG = target + '_defconfig'
	if args.ddrc == "":
		DDRC_IMG_PATH = os.path.join(
			SRC_TOP_PATH, "ddrc_bin", CHIP, f"ddrc_init_{PLAT}.bin")
	else:
		DDRC_IMG_PATH = os.path.abspath(args.ddrc)

	OUTPUT_DIR = os.path.join(OUTPUT_DIR, target)

	check_output_dir(OUTPUT_DIR, args.re_build)
	gen_config(TARGET_DEFCONFIG, VERBS, OUTPUT_DIR, args.re_config)
	mk_img(0, VERBS, OUTPUT_DIR)

