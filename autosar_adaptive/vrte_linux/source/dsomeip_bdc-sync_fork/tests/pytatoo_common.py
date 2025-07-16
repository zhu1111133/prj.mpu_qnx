import os
import shutil

def copy_common_libs(lib_dst: str):
    os.makedirs(lib_dst, exist_ok=True)

    # com user lib & pipc
    shutil.copy("_bin/lib/libpipc.so", lib_dst)
    shutil.copy("_bin/lib/libcom-communication-manager.so", lib_dst)

