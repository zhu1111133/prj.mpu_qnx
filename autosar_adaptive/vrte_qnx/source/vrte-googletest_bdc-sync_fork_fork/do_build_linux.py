#********************************************************************************************************************
#*                                                                                                                  *
#* COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.                                                *
#* The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
#* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
#* All rights reserved in the event of the grant of a patent, utility model or design.                              *
#*                                                                                                                  *
#********************************************************************************************************************


#************************************************************************************************************************************
#*  os         --> This module provides functions to get current working directory, basename, to join path with file, list directories etc....
#*  shutil     --> This module provides functions to delete entire directory tree, to copy from src to dest etc...
#*  subprocess --> This module allows to spawn processes, connect to their input/output/error pipes, and obtain their return codes.
#*  fnmatch    --> This module provides filenames matching with shell patterns.
#*  argparse   --> Command-line parsing library
#*  zipfile    --> This module provides fuctions to Read and write ZIP files.

#*  USAGE --> do_build_linux.py

#*************************************************************************************************************************************

import os
import shutil
import subprocess
import fnmatch
import argparse
import zipfile

APP_NAME = 'googletest'
ProjRoot = os.getcwd()
SRC_DIR = os.path.join(ProjRoot, APP_NAME)

def build_aarch64(toolchain):
    OS = 'qnx'
    ARCH = 'aarch64'
    TARGET = OS + '_' + ARCH
    bin_dir = '_bin_' + TARGET
    build_dir = '_build_' + TARGET
    try:
        os.mkdir(os.path.join(ProjRoot, bin_dir))
    except OSError as error:
        print(error)

    try:
        os.mkdir(os.path.join(ProjRoot, build_dir))
    except OSError as error:
        print(error)

    os.chdir(build_dir)
    CMAKE_TOOLCHAIN = '-DCMAKE_TOOLCHAIN_FILE' + '=' + toolchain
    #EM_CONFIG = '-DEM_CONF' + '=' + config
    CMAKE_TOOLCHAIN_FILE = 'cmake -G "Unix Makefiles" -DDEBUG_LEVEL=DEBUG_LEVEL_INFO  -DNOLEGACY=1 -DTESTING=1 -DTARGET=QNX ' + CMAKE_TOOLCHAIN
    subprocess.call(CMAKE_TOOLCHAIN_FILE + ' ' + SRC_DIR, shell=True)
    subprocess.call('make', shell=True)
    DEST_DIR = 'DESTDIR' + '=' + os.path.join(ProjRoot, bin_dir)
    subprocess.call('make install' + ' ' + DEST_DIR, shell=True)

    ####VersionInfo
    VERSION_FILE_PATH = os.path.join(ProjRoot, bin_dir, 'usr', 'share', 'doc', 'versions')
    VERSION_TXT = APP_NAME + '.txt'
    VERSION_FILE = os.path.join(VERSION_FILE_PATH, VERSION_TXT)
    try:
        os.makedirs(VERSION_FILE_PATH)
    except OSError as error:
        print(error)

    os.chdir(SRC_DIR)
    subprocess.call('git rev-parse --abbrev-ref HEAD > ' + VERSION_FILE, shell=True)
    subprocess.call('git describe --tags >> ' + VERSION_FILE, shell=True)
    subprocess.call('git rev-parse HEAD >> ' + VERSION_FILE, shell=True)
    os.chdir(os.path.join(ProjRoot, bin_dir))
    subprocess.call('tree /F /A >> ' + VERSION_FILE, shell=True)
    os.chdir('../../')

    ####License
    os.chdir(ProjRoot)
    LICENSE_DIR = os.path.join(ProjRoot, bin_dir, 'usr', 'share', 'doc', 'licenses', APP_NAME)
    try:
        os.makedirs(LICENSE_DIR)
    except OSError as error:
        print(error)

    src1 = os.path.join(SRC_DIR, 'googletest', 'LICENSE')
    dest1 = os.path.join(LICENSE_DIR, 'googletest-LICENSE')
    with open(src1) as f:
        with open(dest1, "w") as f1:
            for line in f:
                f1.write(line)

    src2 = os.path.join(SRC_DIR, 'googlemock', 'LICENSE')
    dest2 = os.path.join(LICENSE_DIR, 'googlemock-LICENSE')
    with open(src2) as f:
        with open(dest2, "w") as f1:
            for line in f:
                f1.write(line)

    shutil.move(os.path.join(ProjRoot, bin_dir) + '/usr/local/include' , os.path.join(ProjRoot, bin_dir) + '/usr')
    shutil.move(os.path.join(ProjRoot, bin_dir) + '/usr/local/lib' , os.path.join(ProjRoot, bin_dir) + '/usr')
    os.rmdir(os.path.join(ProjRoot, bin_dir) + '/usr/local')

def build_x86_64(toolchain):
    OS = 'qnx'
    ARCH = 'x86_64'
    TARGET = OS + '_' + ARCH
    bin_dir = '_bin_' + TARGET
    build_dir = '_build_' + TARGET
    try:
        os.mkdir(os.path.join(ProjRoot, bin_dir))
    except OSError as error:
        print(error)

    try:
        os.mkdir(os.path.join(ProjRoot, build_dir))
    except OSError as error:
        print(error)

    os.chdir(build_dir)
    CMAKE_TOOLCHAIN = '-DCMAKE_TOOLCHAIN_FILE' + '=' + toolchain
    #EM_CONFIG = '-DEM_CONF' + '=' + config
    CMAKE_TOOLCHAIN_FILE = 'cmake -G "Unix Makefiles" -DDEBUG_LEVEL=DEBUG_LEVEL_INFO  -DNOLEGACY=1 -DTESTING=1 -DTARGET=GCC ' + CMAKE_TOOLCHAIN
    subprocess.call(CMAKE_TOOLCHAIN_FILE + ' ' + SRC_DIR, shell=True)
    subprocess.call('make', shell=True)
    DEST_DIR = 'DESTDIR' + '=' + os.path.join(ProjRoot, bin_dir)
    subprocess.call('make install' + ' ' + DEST_DIR, shell=True)

    ####VersionInfo
    VERSION_FILE_PATH = os.path.join(ProjRoot, bin_dir, 'usr', 'share', 'doc', 'versions')
    VERSION_TXT = APP_NAME + '.txt'
    VERSION_FILE = os.path.join(VERSION_FILE_PATH, VERSION_TXT)
    try:
        os.makedirs(VERSION_FILE_PATH)
    except OSError as error:
        print(error)

    os.chdir(SRC_DIR)
    subprocess.call('git rev-parse --abbrev-ref HEAD > ' + VERSION_FILE, shell=True)
    subprocess.call('git describe --tags >> ' + VERSION_FILE, shell=True)
    subprocess.call('git rev-parse HEAD >> ' + VERSION_FILE, shell=True)
    os.chdir(os.path.join(ProjRoot, bin_dir))
    subprocess.call('tree /F /A >> ' + VERSION_FILE, shell=True)
    os.chdir('../../')

    ####License
    os.chdir(ProjRoot)
    LICENSE_DIR = os.path.join(ProjRoot, bin_dir, 'usr', 'share', 'doc', 'licenses', APP_NAME)
    try:
        os.makedirs(LICENSE_DIR)
    except OSError as error:
        print(error)

    src1 = os.path.join(SRC_DIR, 'googletest', 'LICENSE')
    dest1 = os.path.join(LICENSE_DIR, 'googletest-LICENSE')
    with open(src1) as f:
        with open(dest1, "w") as f1:
            for line in f:
                f1.write(line)

    src2 = os.path.join(SRC_DIR, 'googlemock', 'LICENSE')
    dest2 = os.path.join(LICENSE_DIR, 'googlemock-LICENSE')
    with open(src2) as f:
        with open(dest2, "w") as f1:
            for line in f:
                f1.write(line)

    shutil.move(os.path.join(ProjRoot, bin_dir) + '/usr/local/include' , os.path.join(ProjRoot, bin_dir) + '/usr')
    shutil.move(os.path.join(ProjRoot, bin_dir) + '/usr/local/lib' , os.path.join(ProjRoot, bin_dir) + '/usr')
    os.rmdir(os.path.join(ProjRoot, bin_dir) + '/usr/local')

def main():
    parser = argparse.ArgumentParser(description='Enter inputs')
    parser.add_argument('-t1', dest='x86_64_toolchain',
                        help='Enter linux_x86_64_toolchain')
    parser.add_argument('-t2', dest='aarch64_toolchain',
                        help='Enter linux_aarch64_toolchain')

    args = parser.parse_args()

    if args.x86_64_toolchain:
    	build_x86_64(args.x86_64_toolchain)
    if args.aarch64_toolchain:
        build_aarch64(args.aarch64_toolchain)
    if not args.x86_64_toolchain or args.aarch64_toolchain:
        print ("No toolchain available for build")


if __name__ == "__main__":
    main()
