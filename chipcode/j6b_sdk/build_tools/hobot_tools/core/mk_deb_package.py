#!/usr/bin/env python3

import sys
import os
from core_utils import run_shell, get_module_config


class env_setup:

    def __init__(self):
        self.src_topdir = os.getenv('HR_TOP_DIR')
        if not os.path.exists(self.src_topdir):
            print("src top dir not exists !")
            sys.exit(1)
        os.chdir(self.src_topdir)
        self.kconfig = os.getenv('SRC_DEVICE_COMMON_DIR') + \
            "/kconfig_files/Kconfig"
        if not os.path.isfile(self.kconfig):
            print("Kconfig is not exists !")
            sys.exit(1)
        self._config = self.src_topdir + "/out/.config"
        if not os.path.isfile(self._config):
            print(".config is not exists !")
            sys.exit(1)


g_env = None


def get_depends(mod, args):
    if not conf_d.get(mod, None):
        print("mod is not exits")
        sys.exit(1)

    if (not conf_d[mod].get('depends', None) or
            len(conf_d[mod]['depends']) == 0):
        return ""

    dep = []
    for depend in conf_d[mod]['depends']:
        if depend.endswith("-runtime") or depend.endswith("-dev"):
            if args.pkg_type in depend:
                dep.append(f"{depend} (>={conf_d[depend]['version']})")
        else:
            dep.append(
                f"{depend}-{args.pkg_type} (>={conf_d[depend]['version']})"
            )

    return ', '.join(dep)


def mk_deb(args):
    deb_ver = conf_d[args.name]['version']
    deb_name = args.name + f'-{args.pkg_type}'
    deb_dep = get_depends(args.name, args)
    out_debian_dir = args.ori_dir + '/DEBIAN/'
    out_control = out_debian_dir + 'control'
    out_deb_dir = args.out_dir + f'/{args.pkg_type}-pkg/'
    deb_arch = "arm64"

    try:
        os.makedirs(out_debian_dir)
        os.makedirs(out_deb_dir)
    except FileExistsError:
        pass
    try:
        os.makedirs(out_deb_dir)
    except FileExistsError:
        pass

    with open(args.control, 'r') as f_r:
        with open(out_control, 'w') as f_w:
            for line in f_r:
                if 'PKG_NAME' in line:
                    line = line.replace('PKG_NAME', deb_name)
                if 'PKG_VERSION' in line:
                    line = line.replace('PKG_VERSION', deb_ver)
                if 'PKG_DEPEND' in line:
                    line = line.replace('PKG_DEPEND', deb_dep)
                if 'PKG_ARCH' in line:
                    line = line.replace('PKG_ARCH', deb_arch)
                f_w.write(line)
    deb_cmd = ['dpkg-deb', '-b', '--root-owner-group',
               args.ori_dir, out_deb_dir]
    result = run_shell(deb_cmd)
    print(result.stdout.decode('utf-8'))
    if result.returncode != 0:
        print(f"deb package {args.name} create failed\n")
        sys.exit(1)


def mk_src_tar(args):
    deb_ver = conf_d[args.name]['version']
    out_dir = args.out_dir + f'/{args.pkg_type}-pkg/'
    out_file = out_dir + f'{args.name}_{deb_ver}.orig.tar.xz'
    ori_dir = os.path.abspath(args.ori_dir)
    if ori_dir.endswith('/'):
        ori_dir = ori_dir[:-1]
    dir_path = os.path.dirname(ori_dir)
    dir_name = os.path.basename(ori_dir)

    try:
        os.makedirs(out_dir)
    except FileExistsError:
        pass

    tar_cmd = ['tar', 'Jcf', out_file, '-C', dir_path, '--exclude',
               dir_name + '/.git', dir_name]
    result = run_shell(tar_cmd)
    print(result.stdout.decode('utf-8'))
    if result.returncode != 0:
        print(f"package {args.name} create failed\n")
        sys.exit(1)


if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser(description='create deb package')
    parser.add_argument('--name', help="module name")
    parser.add_argument('--control', help="path to contrl file")
    parser.add_argument('--pkg_type', help="package type")
    parser.add_argument('--ori_dir', help="path to src package")
    parser.add_argument('--out_dir', help="path to out deb ")
    args = parser.parse_args()

    conf_d = {}
    g_env = env_setup()
    conf_d = get_module_config(g_env.kconfig, g_env._config)

    if args.pkg_type == 'runtime' or args.pkg_type == 'dev':
        mk_deb(args)
    elif args.pkg_type == 'src':
        mk_src_tar(args)
    else:
        print(f"error package type, {args.pkg_type}")
