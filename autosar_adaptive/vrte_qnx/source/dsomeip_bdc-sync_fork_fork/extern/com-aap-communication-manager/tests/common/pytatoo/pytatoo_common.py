import configparser
import os
import shutil
from pathlib import Path

def copy_common_libs(lib_dst: str):
    os.makedirs(lib_dst, exist_ok=True)
    
    # com user lib & pipc
    shutil.copy("_bin/lib/libpipc.so", lib_dst)
    shutil.copy("_bin/lib/libcom-communication-manager.so", lib_dst)

    if(os.path.isfile("_bin/lib/libheap_tracer.a") and os.path.isfile("_bin/lib/libheap_trace.so")):
        shutil.copy("_bin/lib/libheap_tracer.a", lib_dst)
        shutil.copy("_bin/lib/libheap_trace.so", lib_dst)
