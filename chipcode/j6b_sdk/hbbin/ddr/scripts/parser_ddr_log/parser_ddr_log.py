#!/usr/bin/env python3
# -*- coding=utf-8 -*-

import sys
import os
import argparse
import re
import struct
import zlib
import subprocess
import logging
import draw_diag_train

def str2bool(v):

	if isinstance(v, bool):
		return v
	if v.lower() in ('yes', 'true', 't', 'y', '1'):
		return True
	elif v.lower() in ('no', 'false', 'f', 'n', '0'):
		return False
	else:
		raise argparse.ArgumentTypeError('Boolean value expected.')

def setup_logger():
	# create a logger
	logger = logging.getLogger('parser log')
	logger.setLevel(logging.INFO)  # set the logger level to INFO

	# create a file handler
	stdout_handler = logging.StreamHandler(sys.stdout)
	stdout_handler.setLevel(logging.DEBUG)
	stdout_handler.addFilter(lambda record: record.levelno <= logging.WARNING)

	# create a stream handler for stderr
	stderr_handler = logging.StreamHandler(sys.stderr)
	stderr_handler.setLevel(logging.ERROR)  # set the handler level to ERROR

	# create a formatter and set it for both handlers
	formatter = logging.Formatter('%(asctime)s - %(name)s - %(levelname)s - %(message)s')
	stderr_handler.setFormatter(formatter)
	stdout_handler.setFormatter(formatter)

	# add the handlers to the logger
	logger.addHandler(stderr_handler)
	logger.addHandler(stdout_handler)

	return logger

logger = setup_logger()


def ddr_get_translate_dict(data):
	# find 0x2306 or 0x2311 in the file
	# if "0x2306" in data
	if "0x2306" in data:
		config_path = os.path.join(
			os.path.dirname(__file__),
			'../../drivers/ddr/phy/config/2306/'
		)
	elif "0x2311" in data:
		config_path = os.path.join(
			os.path.dirname(__file__),
			'../../drivers/ddr/phy/config/2311/'
		)
	else:
		logger.error("can not find 0x2306 or 0x2311 in the file")
		exit(1)

	if "0x01a30000" in data:
		config_path = os.path.join(
			config_path,
			'lpddr5/quickboot/snps_ddrp_quickboot_string.c'
		)
		logger.info(f"find quickboot config file: {config_path}")
	else:
		config_path = os.path.join(
			config_path,
			'lpddr5/phyinit/snps_ddrp_training_string.c'
		)
		logger.info(f"find normal config file: {config_path}")

	with open(config_path, 'r') as file:
		dict_data = file.read()

	pattern = r'\{\s*(0x[0-9A-Fa-f]+)\s*,\s*"([^"]+)"\s*\}'
	matches = re.findall(pattern, dict_data)

	result_dict = {
		int(hex_value, 16):
			string_value.encode('utf-8').decode('unicode_escape')
		for hex_value, string_value in matches
	}

	return result_dict


def ddr_translate_hex_to_human_read(file_path, out_path):

	# read the file
	with open(file_path, 'r') as file:
		data = file.read()

	template_dict = ddr_get_translate_dict(data)
	# Match the hexadecimal numbers after DDRC: PMU:
	matches = re.findall(r'DDRC: PMU:((?: 0x[0-9a-fA-F]+)+)', data)
	with open(out_path, 'w') as f:
		# handle each match
		for match in matches:
			# remove all new line characters
			cleaned_match = match.replace('\n', '').replace('\r', '')
			hex_numbers = cleaned_match.strip().split()
			# use the first number as the index
			index_hex = int(hex_numbers[0], 16)
			params = [int(x, 16) for x in hex_numbers[1:]]

			if index_hex in template_dict:
				# format the string using the template
				try:
					formatted_string = template_dict[index_hex] % tuple(params)
					f.write(formatted_string)
				except TypeError as e:
					logger.error(f"Formatting error with {template_dict[index_hex]}: {e}")
					exit(1)
			else:
				logger.error("can not find index_hex 0x%08x in translate template" % index_hex)
				exit(1)

def ddr_translate_raw_bin_to_raw_log(raw_bin_path:str, raw_log_path:str):
	real_bin_path = os.path.expanduser(raw_bin_path)
	if not os.path.exists(real_bin_path):
		logger.error(f"path {real_bin_path} not exit")
		exit(1)

	# get the current script directory
	script_dir = os.path.dirname(os.path.abspath(__file__))
	# construct the path to the parser_raw_bin binary
	parser_raw_bin_path = os.path.join(script_dir, 'parser_raw_bin')
	if not os.path.exists(parser_raw_bin_path):
		logger.error(f"path {parser_raw_bin_path} not exit")
		exit(1)

	try:
		# execute the parser_raw_bin binary with the raw_bin_path as an argument
		result = subprocess.run([parser_raw_bin_path, real_bin_path], capture_output=True, text=True, check=True)

		# write the output to the specified file
		with open(raw_log_path, 'w') as f:
			f.write(result.stdout)

		logger.debug(f"Execution successful, output saved to {raw_log_path}")
	except subprocess.CalledProcessError as e:
		logger.error(f"Execution failed with return code {e.returncode}")
		logger.error(f"Error output: {e.stderr}")

def ensure_directory_exists(directory):
	# Check if the directory exists, if not, create it
	if not os.path.exists(directory):
		os.makedirs(directory)

def translate_human_read_out(human_read_log_path, out_dir):
	eye_out_path = os.path.join(out_dir, "out_eye")
	logger.info(f'translate human read file: "{human_read_log_path}" to eye out path: "{eye_out_path}"')
	ensure_directory_exists(eye_out_path)
	draw_diag_train.handle_train_diag_data(human_read_log_path, eye_out_path)


def translate_hex_log_out(hex_log_path, out_dir):
	human_read_log_path = os.path.join(out_dir, "out_human_read.log")
	logger.info(f'translate hex log file: "{hex_log_path}" to human read log: "{human_read_log_path}"')
	ddr_translate_hex_to_human_read(hex_log_path, human_read_log_path)
	translate_human_read_out(human_read_log_path, out_dir)


def translate_bin_out(intput_file, out_dir):
	hex_log_path = os.path.join(out_dir, "out_hex.log")
	logger.info(f'translate bin file: "{intput_file}" to hex log file: "{hex_log_path}"')
	ddr_translate_raw_bin_to_raw_log(intput_file, hex_log_path)

	translate_hex_log_out(hex_log_path, out_dir)


def parser_input_file(input_path, out_path, type):
	out_dir = os.path.expanduser(out_path)
	intput_file = os.path.expanduser(input_path)
	ensure_directory_exists(out_dir)
	if type == "bin":
		translate_bin_out(intput_file, out_dir)
		return

	if type == "hex":
		translate_hex_log_out(intput_file, out_dir)
		return

	if type == "log":
		translate_human_read_out(intput_file, out_dir)
		return

	logger.error(f"type {type} not correct")
	exit(1)

if __name__ == "__main__":
	parser = argparse.ArgumentParser(formatter_class=argparse.RawTextHelpFormatter)
	parser.add_argument("file", type=str, help="which file to parser")
	parser.add_argument("out_path", type=str, help="where store log out")
	parser.add_argument(
		'--type',
		'-t',
		choices=['bin', 'hex', 'log'],
		required=True,
		help="""Specifies the type of input file;
bin indicates a bin file;
Hex indicates hexadecimal output of the serial port;
log indicates a human-readable log output file."""
	)

	args = parser.parse_args()
	input_file:str = args.file
	out_dir:str = args.out_path
	input_type = args.type

	if not os.path.exists(input_file):
		print(f"path {input_file} not exit")
		exit(1)

	ensure_directory_exists(out_dir)

	parser_input_file(input_file, out_dir, input_type)
	#ddr_translate_raw_bin_to_raw_log("~/tmp/eye_out.bin", "test.log")

	#extract_ddr_quickboot_save_buffer(log_file)
