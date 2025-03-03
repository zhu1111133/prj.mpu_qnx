#! /usr/bin/python3

import sys
import subprocess
sys.path.append('tools/docker/scripts')
from do_test_linux_conan_helper import *

print_help = False
create_image = False
stop = False
clean = False
run_all = False
specific_test = ""

if len(sys.argv) < 2:
    print_help = True

for arg in sys.argv[1:]:
    if arg.find("help") != -1:
        print_help = True
    elif arg == "stop":
        stop = True
    elif arg == "clean":
        clean = True
    elif arg == "run_all":
        run_all = True
    elif arg == "createImage":
        create_image = True
    else:
        specific_test = arg

stop_running_containers()
create_test_list()

if print_help:
    show_help()
    exit(0)

if create_image:
    create_test_image()
    exit(0)

if stop:
    exit(0)

if clean:
    subprocess.Popen(f"sudo rm -rf {DOCKER_PATH}/*", shell=True).wait()
    exit(0)

if run_all:
    run_all_tests()
    exit(0)

if specific_test.endswith("_UT"):
    if run_ut(specific_test) != 0:
        print(Fore.RED + f"Test {specific_test} failed!" + Style.RESET_ALL)
    exit(0)

if specific_test.endswith("_CT"):
    if run_ct(specific_test) != 0:
        print(Fore.RED + f"Test {specific_test} failed!" + Style.RESET_ALL)
    exit(0)

if specific_test.startswith("BT_"):
    if run_bt(specific_test) != 0:
        print(Fore.RED + f"Test {specific_test} failed!" + Style.RESET_ALL)
    exit(0)

if specific_test.startswith("com_example"):
    if run_com_example(specific_test) != 0:
        print(Fore.RED + f"Test {specific_test} failed!" + Style.RESET_ALL)
    exit(0)