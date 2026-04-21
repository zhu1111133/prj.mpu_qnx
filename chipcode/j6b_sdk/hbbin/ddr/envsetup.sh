#!/bin/bash
# Copyright: Horizon Robotic
# Function: This scripts is used to setup environment

function gettop()
{
	local TOPFILE=./envsetup.sh
	if [ -f $TOPFILE ] ; then
		/bin/pwd
	else
		local HERE=$PWD
		local T=
		while [ \( ! \( -f "$TOPFILE" \) \) ] && [ \( "$PWD" != "/" \) ]; do
			\cd ..
			T=$(/bin/pwd -P)
		done
		\cd "$HERE" || exit
		if [ -f "$T/$TOPFILE" ]; then
			echo "$T"
		fi
	fi
}

function print_lunch_menu()
{
	local uname
	uname=$(uname)
	echo
	echo "You're building on" "$uname" echo
	echo "Lunch menu... pick a combo:"

	local i=1
	local choice
	for choice in "${LUNCH_MENU_CHOICES[@]}"
	do
		echo "	 $i. $choice"
		i=$((i+1))
	done

	echo
}

unset LUNCH_MENU_CHOICES
unset LUNCH_MENU_CHOICES_ENV

# prevent unbound variable error
LUNCH_MENU_CHOICES=()

function add_lunch_combo()
{
	local new_combo=$1
	local c
	for c in "${LUNCH_MENU_CHOICES[@]}"; do
		if [ "$new_combo" = "$c" ] ; then
			return
		fi
	done
	LUNCH_MENU_CHOICES+=("$new_combo")
}

function lunch()
{
	local answer

	if [ "$1" ] ; then
		answer=$1
	else
		print_lunch_menu
		echo -n "Which would you like?  "
		read -r answer
	fi

	local selection=

	if [ -z "$answer" ]
	then
		echo
		echo "Invalid lunch combo: $answer"
		return 1
	elif (echo -n "$answer" | grep -q -e "^[0-9][0-9]*$")
	then
		if [ "$answer" -le ${#LUNCH_MENU_CHOICES[@]} ] && [ "$answer" -gt 0 ]
		then
			selection=${LUNCH_MENU_CHOICES[$((answer-1))]}
		fi
	else
		local _answer
		for _answer in ${LUNCH_MENU_CHOICES[*]}
		do
			if [ "$_answer" = "$answer" ];then
				selection=$answer
			fi
		done
	fi

	if [ -z "$selection" ]
	then
		echo
		echo "Invalid lunch combo: $answer"
		return 1
	fi

	local selection_tmp=${selection%%.*}
	local platform=${selection_tmp##*-}
	local rest=${selection_tmp%-*}
	local vendor=${rest%%_*}
	local project=${rest#*_}

	if [ "$selection" != "${vendor}_${project}-${platform}" ];then
		echo "lunch combo error, format: vendor_project_platform"
		echo "Example: horizon_j6p-sigi"
		return 1
	fi

	export TARGET_PROJECT=$project
	export TARGET_PLATFORM=$platform

	if [ "$TARGET_PROJECT" = "j6p" ];then
		export TARGET_DEFCONFIG=sigi_ddr_j6p_a78_defconfig
		export PRJ_FUNCTION=./build/sigi/sigi_build.sh
	elif [ "$TARGET_PROJECT" = "j6e" ];then
		export TARGET_DEFCONFIG=sigi_ddr_j6e_a78_defconfig
		export PRJ_FUNCTION=./build/sigi/sigi_build.sh
	fi
	printconfigs
}


function printconfig()
{
	if [ -n "$1" ];then
		str=$(export|grep " $1=")
		echo "$1=${str#*=}"
	fi
}


function printconfigs()
{
	echo "========================================="
	# printconfig ARCH
	# printconfig CROSS_COMPILE
	# printconfig TARGET_VENDOR
	printconfig TARGET_PLATFORM
	printconfig TARGET_PROJECT
	printconfig TARGET_DEFCONFIG
	# printconfig TARGET_MODE
	echo "========================================="
}

if [ "x$SHELL" != "x/bin/bash" ]; then
	case $(ps -o command -p $$) in
		*bash*)
			;;
		*)
			echo "WARNING: Only bash is supported, use of other shell would lead to erroneous results"
			;;
	esac
fi

if [ -n "${BASH_SOURCE[0]}" ]; then
	THIS_SCRIPT=${BASH_SOURCE[0]}
else
	THIS_SCRIPT="$(pwd)/setenv"
fi

if [ "$0" = "$THIS_SCRIPT" ]; then
	echo "Error: This script needs to be sourced. Please run as '. $THIS_SCRIPT'"
	exit 1
fi

TOPDIR=$(gettop)
export TOPDIR
unset THIS_SCRIPT
echo "TOPDIR: $TOPDIR"

# Execute the contents of any prjsetup.sh files we can find.
for f in $(test -d build && find -L build -maxdepth 4 -name 'prjsetup.sh' 2> /dev/null | LC_ALL=en_US.utf8 sort)
do
	echo "including $f"
	# shellcheck source=/dev/null
	. "$f"
done
unset f

SOURCE_ENVSETUP="true"
export SOURCE_ENVSETUP
