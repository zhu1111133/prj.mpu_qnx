#!/bin/bash

mrctrl0_addr=0
mrctrl1_addr=0
mrstat_addr=0
mrrdata0_addr=0
ddrbase=0
ddrsys_max_num=0
ddrch_gap=0x800000
ddrsys_gap=0

# Global variable to store OS type
CURRENT_OS=""

# --- OS Detection Logic ---
uname_output=$(uname -a)
if [[ "$uname_output" == *"QNX"* ]]; then
    CURRENT_OS="QNX"
elif [[ "$uname_output" == *"Linux"* ]]; then
    CURRENT_OS="Linux"
else
    echo "Error: Unsupported Operating System. uname -a output: $uname_output"
    exit 1
fi

# Helper function to handle devmem write syntax based on OS
function reg_write() {
	local addr=$1
	local val=$2

	if [ "$CURRENT_OS" == "QNX" ]; then
		# QNX format: devmem addr val
		devmem $addr $val > /dev/null
	else
		# Linux format: devmem addr 32 val
		devmem $addr 32 $val > /dev/null
	fi
}

# Function to read data and process the byte logic
function process_result() {
	# Read the raw output from the register
	# On your system, this might return "0xAddr=0xValue"
	local raw_output=$(devmem $mrrdata0_addr)

	# --- FIX START ---
	# Extract the value part.
	# ${raw_output##*=} removes everything up to and including the last '='.
	# If there is no '=', it keeps the original string.
	local raw_hex=${raw_output##*=}

	# Remove any potential whitespace/newlines just in case
	raw_hex=$(echo $raw_hex | tr -d '[:space:]')
	# --- FIX END ---

	# Convert hex to decimal for bitwise operations
	# Now raw_hex should be just "0x400" (or similar), which printf accepts.
	local val=$(printf "%d" $raw_hex)

	# Extract Byte 0 (bits 0-7) and Byte 1 (bits 8-15)
	local byte0=$((val & 0xFF))
	local byte1=$(( (val >> 8) & 0xFF ))

	# Logic implementation
	if [ $byte0 -ne 0 ] && [ $byte1 -ne 0 ]; then
		echo "Error: Invalid data, both Byte0 (0x$(printf %x $byte0)) and Byte1 (0x$(printf %x $byte1)) are non-zero."
		exit 1
	elif [ $byte0 -ne 0 ]; then
		printf "0x%x\n" $byte0
	elif [ $byte1 -ne 0 ]; then
		printf "0x%x\n" $byte1
	else
		# Both are 0
		echo "0x0"
	fi
}

function j6_get_ddrbase_from_ddrsys_and_ch() {
	ddrsys=$1
	ch=$2

	if [ ! -f /sys/class/boardinfo/soc_name ]; then
		echo "Error: /sys/class/boardinfo/soc_name not found."
		exit 1
	fi

	# get chip name from /sys/class/boardinfo/soc_name
	# Use tr to remove null bytes or newlines
	soc_name=$(cat /sys/class/boardinfo/soc_name | tr -d '\0')

	# if soc_name == J6P
	if [ "$soc_name" == "J6P" ]; then
		ddrbase=0x40000000
		ddrsys_gap=0x3000000

		# Default to 8
		ddrsys_max_num=8

		# Check pg_map for J6P specific logic
		if [ -f /sys/class/boardinfo/pg_map ]; then
			pg_map_raw=$(cat /sys/class/boardinfo/pg_map | tr -d '\0' | tr -d '[:space:]')
			# Convert to integer (handles 0x prefix if present)
			pg_map_val=$(printf "%d" "$pg_map_raw")

			# Check Bit 26: (val >> 26) & 1
			bit_26=$(( (pg_map_val >> 26) & 1 ))

			if [ $bit_26 -eq 1 ]; then
				ddrsys_max_num=6
				# echo "Debug: J6P pg_map bit26 is 1, setting ddrsys_max_num to 6"
			else
				ddrsys_max_num=8
				# echo "Debug: J6P pg_map bit26 is 0, setting ddrsys_max_num to 8"
			fi
		else
			# Fallback if pg_map doesn't exist, keep default 8 or warn
			echo "Warning: /sys/class/boardinfo/pg_map not found for J6P, defaulting to 8 ddrsys." >&2
		fi
	# if soc_name == J6E or J6M
	elif [ "$soc_name" == "J6E" ] || [ "$soc_name" == "J6M" ]; then
		ddrbase=0x3a000000
		ddrsys_max_num=3
		ddrsys_gap=0x2000000
	# if soc_name == J6B
	elif [ "$soc_name" == "J6B" ]; then
		ddrbase=0x26000000
		ddrsys_max_num=1
		ddrsys_gap=0x2000000
	else
		echo "soc_name $soc_name is invalid"
		exit 1
	fi

	# $ddrsys >= $ddrsys_max_num is invalid
	if [ $ddrsys -ge $ddrsys_max_num ]; then
		echo "ddrsys $ddrsys is invalid (max $((ddrsys_max_num - 1)))"
		exit 1
	fi

	if [ $ch -gt 1 ]; then
		echo "ch $ch is invalid"
		exit 1
	fi

	ddr_reg_base=$(($ddrbase + $ddrsys * $ddrsys_gap + $ch * $ddrch_gap))

	# Use printf for cleaner hex formatting
	# MRCTRL0 = base + 0x10080
	mrctrl0_addr=$(printf "0x%x" $(($ddr_reg_base + 0x10080)))

	# MRCTRL1 = base + 0x10084
	mrctrl1_addr=$(printf "0x%x" $(($ddr_reg_base + 0x10084)))

	# MRSTAT = base + 0x10090
	mrstat_addr=$(printf "0x%x" $(($ddr_reg_base + 0x10090)))

	# MRRDATA0 = base + 0x10094
	mrrdata0_addr=$(printf "0x%x" $(($ddr_reg_base + 0x10094)))
}

function j6_mrr() {
	rank=$1
	mr_addr=$2

	write_val_int=$(($mr_addr << 8))
	write_val=$(printf "0x%x" $write_val_int)

	if [ $rank -eq 0 ]; then
		reg_write $mrctrl0_addr 0x1000011
		reg_write $mrctrl1_addr $write_val
		reg_write $mrctrl0_addr 0x81000011
	elif [ $rank -eq 1 ]; then
		reg_write $mrctrl0_addr 0x1000021
		reg_write $mrctrl1_addr $write_val
		reg_write $mrctrl0_addr 0x81000021
	else
		echo "rank $rank is invalid"
		exit 1
	fi

	# Process the read result
	process_result
}

function j6_mrw() {
	rank=$1
	mr_addr=$2
	mr_val=$3

	write_val_int=$(( ($mr_addr << 8) | $mr_val ))
	write_val=$(printf "0x%x" $write_val_int)

	# if rank is 0, val is 0x1000010
	# if rank is 1, val is 0x1000020
	if [ $rank -eq 0 ]; then
		reg_write $mrctrl0_addr 0x1000010
		reg_write $mrctrl1_addr $write_val
		reg_write $mrctrl0_addr 0x81000010
	elif [ $rank -eq 1 ]; then
		reg_write $mrctrl0_addr 0x1000020
		reg_write $mrctrl1_addr $write_val
		reg_write $mrctrl0_addr 0x81000020
	else
		echo "rank $rank is invalid"
		exit 1
	fi

	# Trigger status read (suppressed)
	devmem $mrstat_addr > /dev/null
}

function help() {
	echo "Usage: $0 r/w ddrsys ch rank mr_addr [mr_val]"
}

if [ $# -lt 5 ]; then
	help
	exit 1
fi

op=$1
ddrsys=$2
ch=$3
rank=$4
mr_addr=$5

j6_get_ddrbase_from_ddrsys_and_ch $ddrsys $ch

if [ "$op" == "r" ]; then
	j6_mrr $rank $mr_addr
elif [ "$op" == "w" ]; then
	if [ -z "$6" ]; then
		echo "Error: mr_val is required for write operation"
		help
		exit 1
	fi
	mr_val=$6
	j6_mrw $rank $mr_addr $mr_val
else
	echo "invalid op: $op"
	exit 1
fi