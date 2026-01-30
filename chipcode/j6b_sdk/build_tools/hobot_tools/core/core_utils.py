#!/usr/bin/env python3

import os
import sys
import logging
import subprocess
from kconfiglib import Kconfig, Symbol, MENU

def run_shell(cmdline):
    print(' '.join(cmdline))
    done_proc = subprocess.run(
        cmdline, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    return done_proc


def parse_config(node, menu_name, mod_d, conf_d):
    while node:
        mod_path = ""
        depends = []
        if node.item == MENU:
            menu_name = node.prompt[0]
            mod_d = {}
        elif isinstance(node.item, Symbol):
            # Environment variable not supported '-'
            if '-' in menu_name:
                mod_cfg_name = "HB_PKG_" + \
                    menu_name.replace('-', '_').upper()
            else:
                mod_cfg_name = "HB_PKG_" + menu_name.upper()
            if mod_cfg_name == node.item.name:
                for select in node.item.selects:
                    if select[0].user_value is None:
                        continue
                    dep_cfg_name = select[0].name
                    depends.append(
                        "_".join(dep_cfg_name.split('_')[2:]).lower())
                if len(depends) != 0:
                    mod_d['depends'] = list(set(depends))
                if node.item.str_value == "n":
                    mod_d['skip_build'] = True
            elif mod_cfg_name + "_USE_REMOTE" == node.item.name:
                mod_use_prebuilt = node.item.str_value
                if mod_use_prebuilt:
                    mod_d['use_prebuilt'] = mod_use_prebuilt
            elif mod_cfg_name + "_USE_PREBUILT" == node.item.name:
                mod_use_prebuilt = node.item.str_value
                if mod_use_prebuilt:
                    mod_d['use_prebuilt'] = mod_use_prebuilt
            elif mod_cfg_name + "_PATH" == node.item.name:
                mod_path = node.item.str_value
                if mod_path:
                    mod_d['path'] = mod_path
            elif mod_cfg_name + "_VERSION" == node.item.name:
                mod_ver = node.item.str_value
                if mod_ver:
                    mod_d['version'] = mod_ver
            elif mod_cfg_name + "_DEV_DEB" == node.item.name:
                mod_ver = node.item.str_value
                if mod_ver:
                    mod_d['dev'] = mod_ver
            elif mod_cfg_name + "_RUNTIME_DEB" == node.item.name:
                mod_ver = node.item.str_value
                if mod_ver:
                    mod_d['runtime'] = mod_ver
            elif mod_cfg_name + "_SRC_TAR" == node.item.name:
                mod_ver = node.item.str_value
                if mod_ver:
                    mod_d['src'] = mod_ver
        if node.list:
            parse_config(node.list, menu_name, mod_d, conf_d)
        if mod_d:
            conf_d[menu_name] = mod_d
        node = node.next


def find_package_config(node, conf_d):
    while node:
        if node.item == MENU:
            if "Pakcage Configurations" in node.prompt[0] or \
               "Testcase Configurations" in node.prompt[0]:
                parse_config(node, "", {}, conf_d)

        if node.list:
            find_package_config(node.list, conf_d)

        node = node.next


def check_package_config(conf_d):
    for k, v in conf_d.items():
        if v.get('depends', None):
            for index, depend in enumerate(v['depends']):
                if depend in conf_d:
                    continue
                else:
                    conf_d[k]['depends'][index] = depend.replace('_', '-')


def get_module_config(kconfig, _config):
    conf_d = {}
    os.environ['CONFIG_'] = "export "
    kconf = Kconfig(kconfig)
    kconf.load_config(_config)
    find_package_config(kconf.top_node, conf_d)
    check_package_config(conf_d)
    return conf_d


def trans_unit(arg, unit, blk_sz):
    arg.lower()
    unit.lower()
    if unit == "b":
        if arg.isdigit():
            return int(arg)
        if not arg[:-1].isdigit():
            print("Error: Unknown size {}".format(arg))
            sys.exit()
        size = int(arg[:-1])
        if arg.endswith("k"):
            return size * 1024
        if arg.endswith("m"):
            return size * 1024 * 1024
        if arg.endswith("g"):
            return size * 1024 * 1024 * 1024
        if arg.endswith("s"):
            return size * blk_sz
    if unit == "s":
        if arg.isdigit():
            return int(arg) // blk_sz
        if not arg[:-1].isdigit():
            print("Error: Unknown size {}".format(arg))
            sys.exit()
        size = int(arg[:-1])
        if arg.endswith("k"):
            return size * 1024 // blk_sz
        if arg.endswith("m"):
            return size * 1024 * 1024 // blk_sz
        if arg.endswith("g"):
            return size * 1024 * 1024 * 1024 // blk_sz
        if arg.endswith("s"):
            return size * 512 // blk_sz
    elif unit == "k":
        if arg.isdigit():
            return int(arg) // 1024
        if not arg[:-1].isdigit():
            print("Error: Unknown size {}".format(arg))
            sys.exit()
        size = int(arg[:-1])
        if arg.endswith("k"):
            return size
        if arg.endswith("m"):
            return size * 1024
        if arg.endswith("g"):
            return size * 1024 * 1024
        if arg.endswith("s"):
            return size * blk_sz // 1024
    elif unit == "m":
        if arg.isdigit():
            return int(arg) // 1024 // 1024
        if not arg[:-1].isdigit():
            print("Error: Unknown size {}".format(arg))
            sys.exit()
        size = int(arg[:-1])
        if arg.endswith("k"):
            return size // 1024
        if arg.endswith("m"):
            return size
        if arg.endswith("g"):
            return size * 1024
        if arg.endswith("s"):
            return size * blk_sz // 1024 // 1024

    print("Error: Unknown size {}".format(arg))
    sys.exit(-1)


def trans_fstype(part_type):
    if part_type in ("ext2", "ext3", "ext4"):
        return part_type, part_type
    elif part_type == "fat32":
        return "vfat -F 32", "vfat"
    elif part_type == "fat16":
        return "vfat -F 16", "vfat"
    elif part_type == "squashfs":
        return part_type, part_type
    elif not part_type:
        return part_type, None
    else:
        print("Error: Unsupport filesystem type: ", part_type)
        sys.exit()


def is_newer(fileA, fileB):
    '''
    If fileA is updated compared with fileB according to the modification time,
    return True, otherwise, return False
    '''
    if not os.path.exists(fileA) or not os.path.exists(fileB):
        logging.error("{} or {} not exists".format(fileA, fileB))
        return False
    if (os.stat(fileA, follow_symlinks=False).st_mtime -
            os.stat(fileB, follow_symlinks=False).st_mtime) > 1:
        return True
    else:
        return False
