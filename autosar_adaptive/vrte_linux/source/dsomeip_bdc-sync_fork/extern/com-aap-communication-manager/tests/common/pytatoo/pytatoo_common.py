import configparser
import os
import shutil
from pathlib import Path

def copy_common_libs(lib_dst: str):
    os.makedirs(lib_dst, exist_ok=True)
    
    # com user lib & pipc
    shutil.copy("_bin/lib/libpipc.so", lib_dst)
    shutil.copy("_bin/lib/libcom-communication-manager.so", lib_dst)
    
    # googletest
    config = configparser.ConfigParser(allow_no_value=True)
    config.read("conanbuildinfo.txt")
    libdirs = config["libdirs"]
    if not libdirs:
        raise ValueError("Couldn't get googletest libs.")
    for path in libdirs:
        if "googletest-vrte" in path:
            for file_name in os.listdir(path):
                if ".so" in file_name:
                    shutil.copy(Path(path, file_name), lib_dst)
            break

    # libctc
    ctc_lib = Path("_bin/share/tests/UTs/lib/libctchota.so")
    if ctc_lib.exists():
        shutil.copy(ctc_lib, lib_dst)
