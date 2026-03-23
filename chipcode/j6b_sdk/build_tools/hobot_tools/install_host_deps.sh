#!/bin/bash

ECHO_E="echo -e"
RED='\033[0;31m'
GREEN='\033[0;32m'
NC='\033[0m' # No Color

py_cmd="python3"
py_venv_path="${HOME}/.local/build-python3-env"
py_venv_activate="${py_venv_path}/bin/activate"
py3VerCmd="${py_cmd} --version 2>&1"
origPy3Ver="$(${py3VerCmd})"

rel_path="$(dirname $(realpath --relative-to=$(pwd) $0))"
# for lantin hypervisor
if [ x"$HB_PKG_LANTINHV" == x"y" ];then
	req_txt="${rel_path}/requirements_lantin.txt"
else
	req_txt="${rel_path}/requirements.txt"
fi

function py_ver_satisfied()
{
	if [ $# -eq 2 ];then
		pyVer=$0
	else
		pyVer=${origPy3Ver}
	fi
	pyVer=${pyVer#* }
	ver_nums=(${pyVer//./ })
	# requirement: ver_nums[0]: Major >= 3, ver_nums[1]: Minior >= 8
	if [ "${ver_nums[0]}" -lt 3 ] || [ "${ver_nums[1]}" -lt 8 ];then
		echo 0
	else
		echo 1
	fi
}

function py3_venv_setup()
{
	cur_venv_path="$1"
	cur_venv_activate="$2"
	echo -e "Initializing python3 virtual environment"
	if [ "$(py_ver_satisfied)" -ne 1 ];then
		echo "Default python version less than Python3.8, forcing python3.8"
		py_cmd="python3"
	fi
	if [ "$(py_ver_satisfied "$("${py_venv_path}"/bin/python --version 2>&1)")" -ne 1 ];then
		${ECHO_E} "Old python3 venv version less than Python 3.8, recreating!"
		rm -rf "${py_venv_path}"
	fi
	if [ ! -f "${cur_venv_activate}" ];then
		${py_cmd} -m venv "${cur_venv_path}" || {
			echo "Error: Python virtual environment setup failed! Abort!"
			return 1
		}
	fi
	source "${cur_venv_activate}"
	${py_cmd} -m pip install --upgrade pip
	pip install -r "${req_txt}"
}


if [ "$UID" != "0" ];then
	${ECHO_E} "${RED}Non-root${NC} inistializing in process, ${RED}ONLY${NC} Initializing python3 virtual env!"
	py3_venv_setup "${py_venv_path}" "${py_venv_activate}" || {
		${ECHO_E} "Python3 virtual environment initializaiton ${RED}FAILED${NC}, Abort!"
		exit 1
	}
	exit 0
fi

# Everything after this line will be executed in sudo mode
userHome="$(getent passwd "${SUDO_UID}" | awk -F ':' '{print $6}')"
py_venv_path="${userHome}/.local/build-python3-env"
py_venv_activate="${py_venv_path}/bin/activate"

apt update
if [ "$(py_ver_satisfied)" -ne 1 ];then
	${ECHO_E} "\nMinimum Python version requirment of python3 not satisfied: ${origPy3Ver}"
	${ECHO_E} "Installation of python3 ${RED}WILL Change${NC} the default version of Python3"
	${ECHO_E} "Please take caution before coninuing, after installation of python3,"
	${ECHO_E} "\"update-alternatives\" will be called for setting default python3"
	origPy3Cmd="$(which python3)"
	if [[ -x "${origPy3Cmd}" ]];then
		${ECHO_E} "Changing original python3 ${RED}${origPy3Cmd}${NC} priority to 99"
		sudo update-alternatives --install /usr/bin/python3 python3 "${origPy3Cmd}" 99
	fi
	${ECHO_E} "Installing python3 and python3-venv"
	sudo apt install -y python3 python3-venv
	${ECHO_E} "Changing python3 alternatives to auto mode!"
	sudo update-alternatives --auto python3
	${ECHO_E} "Current default python3 version: ${RED}$(${py3VerCmd})${NC}\n"
else
	echo "Minimum Python version requirement satified with: ${origPy3Ver}"
fi

py3_venv_setup "${py_venv_path}" "${py_venv_activate}" || {
	${ECHO_E} "Python3 virtual environment initializaiton ${RED}FAILED${NC}, Abort!"
	exit 1
}
${ECHO_E} "\nPython environment set up ${GREEN}Successful${NC}\n"

general_deps="tree bc hashdeep"
docker_deps="docker.io"
build_deps="build-essential make cmake bison flex ccache zlib1g-dev libssl-dev liblz4-tool lz4"
toolchain_deps=""
sparseimg_deps="android-sdk-libsparse-utils"
extfs_deps="e2fsprogs"
fatfs_deps="dosfstools mtools"
mtd_deps="mtd-utils"
selinux_deps="libpcre3-dev checkpolicy"

#TODO: Clean up packages not neccessary for ubuntu rootfs build
ubuntu_rootfs_deps="apt-cacher-ng ca-certificates libfdt-dev device-tree-compiler pv lzop zip unzip binfmt-support \
debootstrap debian-keyring debian-archive-keyring pkg-config ntpdate gawk qemu-user-static u-boot-tools uuid-dev \
libusb-1.0-0-dev fakeroot parted libncurses5-dev ncurses-term ncurses-base whiptail f2fs-tools libfile-fcntllock-perl \
rsync nfs-kernel-server btrfs-progs p7zip-full kmod imagemagick curl patchutils linux-base \
swig acl python3-dev python3-distutils locales pixz dialog systemd-container udev lib32stdc++6 libc6-i386 libbison-dev \
libfl-dev cryptsetup gpg gnupg1 gpgv1 gpgv2 cpio aria2 pigz dirmngr distcc dos2unix"

burn_img_deps="fastboot dfu-util"
# for lantin hypervisor
if [ x"$HB_PKG_LANTINHV" == x"y" ];then
	lantin_deps="dialog ninja-build libxml2-utils libarchive-dev haskell-stack"
else
	lantin_deps=""
fi

ubuntu_release="$(lsb_release -rs)"
ubuntu_ver_nums=(${ubuntu_release//./ })
if [ "${ubuntu_ver_nums[0]}" -lt 22 ];then
	# make_ext4fs in android-sdk-ext4-utils is used to append file contexts
	# but is deprecated in jammy
	selinux_deps="${selinux_deps} android-sdk-ext4-utils"
fi

all_deps="${general_deps} ${docker_deps} ${build_deps} ${extfs_deps} \
${toolchain_deps} ${sparseimg_deps} ${fatfs_deps} ${mtd_deps} ${selinux_deps} ${ubuntu_rootfs_deps} ${burn_img_deps} ${lantin_deps}"

${ECHO_E} "Start Handling apt dependencies:"
apt install -y ${all_deps}
