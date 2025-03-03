import logging
import os
import argparse
from pathlib import Path
import stat

def parse_sanitizer_args(parser : argparse.ArgumentParser):
    """
    Extends argument parser with sanitizer options
    Usage Examples: 
        --sanitize address 
        --sanitize thread
        --sanitize undefined
    
    Combinations are possible as well:
        --sanitize address undefined
    """
    parser.add_argument('--sanitize', nargs='*', choices=["thread", "address", "undefined", "none"], help='Execute binaries with compiler sanitizer libraries in LD_LIBRARY_PATH', default='none')

def setup_env(sanitizers : list, target_path : str):
    """
    Creates a central shell script with all environment variables.
    This script is sourced before starting any process on qemu.
    If test image is built with "--sanitize (address, thread, undefined)" then shared libraries for compiler sanitizer
    will be put into the LD_LIBRARY_PATH.

    :param: sanitizers  The sanitizers that shall be enabled
    :param: target_path The target path to copy the shell script for deployment
    """
    logging.info("Using sanitizers: " + str(sanitizers))
    supp_path="/opt/vrte/debug_apps"
    phm_setup = """#! /bin/sh
export LD_LIBRARY_PATH=/opt/vrte/lib:$LD_LIBRARY_PATH
"""
    if "none" not in sanitizers:
        phm_setup += "export LD_LIBRARY_PATH=/opt/vrte/extracted-devtools/usr/lib/:$LD_LIBRARY_PATH\n"
    if "address" in sanitizers:
        phm_setup += f"""export LD_PRELOAD=/opt/vrte/extracted-devtools/usr/lib/libasan.so.5
export ASAN_OPTIONS='new_delete_type_mismatch=0 halt_on_error=0 suppressions={supp_path}/asan_suppressions.txt'
export LSAN_OPTIONS='fast_unwind_on_malloc=0 suppressions={supp_path}/lsan_suppressions.txt'
"""
    if "thread" in sanitizers:
        phm_setup += f"export TSAN_OPTIONS=\'no_huge_pages_for_shadow=0 suppressions={supp_path}/tsan_suppressions.txt\'\n"
    if "undefined" in sanitizers:
        phm_setup += f"export UBSAN_OPTIONS=\'suppressions={supp_path}/ubsan_suppressions.txt\'\n"
    
    logging.info("Starting processes with the following environment:\n" + phm_setup)

    # Create shell script in target directory
    path = os.path.join(target_path, "phm_setup.sh")
    with open(path, "w") as f:
        f.write(phm_setup)
    # Set executable bits for shell script
    original_status = os.stat(path)
    os.chmod(path, original_status.st_mode | 0o111)

