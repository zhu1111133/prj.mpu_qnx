#!/usr/bin/env python
import monkey_patch
monkey_patch.mk()

from pathlib import Path as pathlib_Path
from sys import version_info, path as sys_path, exit
import os
import json
import subprocess

# Ensures sys.path is correctly setup
sca_tools_path = pathlib_Path(os.path.join(os.path.dirname(__file__), 'sca_tools'))
sys_path.insert(0, f'{sca_tools_path}')
from swq import swq    # noqa


# python version check
assert version_info >= swq.PYTHON_MINIMUM_VERSION
abs_wsdir = os.path.dirname(__file__)


cmd = "cd {} && git log --pretty=format:\"%H\" -1 "


def run_cmd(command):
    ret = subprocess.run(command,shell=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=1)
    return ret


def get_git_git_version(file):
    # print("get_git_git_version " + file)
    strs = os.path.split(file)
    dir,fileName = strs[0],strs[1]
    content = str(run_cmd(cmd.format(dir)).stdout,"utf-8")
    # print(content)
    return content


def check_tools():
    if os.path.exists(sca_tools_path):
        swq_path = os.path.join(sca_tools_path, 'sca_tools.py')
        if os.path.exists(swq_path):
            git_version = get_git_git_version(swq_path)
            if git_version == '6994dcfe3deadd39f3ac20ee94882fd79e74c045':
                return True
            else:
                print('Error: Terminated with a wrong sca_tools version error, please checkout commit 6994dcfe3deadd39f3ac20ee94882fd79e74c045 (HEAD -> master, tag: v1.10.4, origin/master, origin/HEAD)')
                exit
        else:
            print('Error: sca_tools.py file not found')
            exit
    else:
        print('Error: scat_tools directory not found')
        exit


def run():
    swq.run()

def patch_config():
    common_config_path = os.path.join(abs_wsdir, 'sca_tools/swq/common/params/common_params.json')
    with open(common_config_path, 'r') as f:
        data = json.load(f)
    if data["parameters"]["PROJECT_ROOT"]["type"] != "path":
        data["parameters"]["PROJECT_ROOT"]["type"] = "path"
        with open(common_config_path, 'w') as f:
            json.dump(data, f)

if __name__ == "__main__":
    check_tools()
    patch_config()
    run()

