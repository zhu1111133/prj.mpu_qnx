#!/usr/bin/env python3
import sys
import os
import json
import glob
import logging
import subprocess

from git.repo import Repo
from datetime import datetime

class env_setup:
    def __init__(self):
        self.target_mode = os.getenv('HR_TARGET_MODE')
        self.top = os.getenv('HR_TOP_DIR')
        self.rootfs_recipes_dir = os.getenv('HR_SRC_MANIFEST_DIR')
        self.rootfs_dev_deb_pkg = os.getenv('ROOTFS_DEV_TAR_PACKAGE')
        self.rootfs_dev_deb_pkg_ver = os.getenv('ROOTFS_DEV_TAR_PKG_VERSION')
        self.deploy_appsdk_dir = os.getenv('DEPLOY_APPSDK_DIR')
        self.product_deb_dir = os.getenv('PRODUCT_DEB_DIR')
        self.product_appsdk_dir = os.getenv('PRODUCT_APPSDK_DIR')
        self.src_sdk_tools_dir = os.getenv('SRC_SDK_TOOLS_DIR')
        self.deploy = os.getenv('TARGET_DEPLOY_DIR')
        self.product_platformsdk_dir = os.getenv('PRODUCT_PLATFORMSDK_DIR')
        self.out_dir = os.getenv('OUTPUT_DIR')
        self.sdk_config = os.getenv('SDK_CONFIG')
        self.vendor = os.getenv('HR_TARGET_VENDOR')
        self.sdk_version = os.getenv("HR_TARGET_VERSION")
        self.sdk_arch = os.getenv("HR_TARGET_ARCHITECTURE")
        self.mod_sig_key_name = os.getenv("KERNEL_MODULE_SIG_KEYS_NAME")


g_env = env_setup()


def RunCommand(cmd):
    """Echo and run the given command.

    Args:
      cmd: the command represented as a list of strings.
    Returns:
      A tuple of the output and the exit code.
    """
    tmp = " ".join(cmd)
    p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    output, _ = p.communicate()
    if p.returncode != 0:
        print("Running: %s" % (tmp))
        print("%s" % (output.rstrip(),))
    return (output, p.returncode)


def mk_deb_package(dir, out, name, ver, arch, maintainer, description):
    """
    @description: make sdk debian package
    ---------
    @param:
        dir: SDK path
        name: deb file name
        ver: SDK package version
        arch: Architecture
        maintainer: maintainer
        description: Description Package
    -------
    @Returns: None
    -------
    """
    debian_path = dir + "/DEBIAN"
    control_file = debian_path + "/control"
    os.mkdir(debian_path)
    with open(control_file, 'w') as f:
        f.write("Package: {}\n".format(name))
        f.write("Version: {}\n".format(ver))
        f.write("Architecture: {}\n".format(arch))
        f.write("Maintainer: {}\n".format(maintainer))
        f.write("Description: {}\n".format(description))
    deb_cmd = ['dpkg-deb', '--build', dir, out]
    RunCommand(deb_cmd)


def mk_appsdk_out_dir(deploy_path_top, product_path_top):
    """
    @description: make appsdk out subdir
    ---------
    @param: top: out appsdk dir
    -------
    @Returns: None
    -------
    """
    if os.path.exists(deploy_path_top):
        os.system('rm -rf {}'.format(deploy_path_top))

    os.makedirs(deploy_path_top)
    os.makedirs(deploy_path_top + "/appuser/hbrootfs")
    os.makedirs(deploy_path_top + "/appuser/rootfs")

    if os.path.exists(product_path_top):
        os.system('rm -rf {}'.format(product_path_top))

    os.makedirs(product_path_top)
    os.makedirs(product_path_top + "/appuser")
    os.makedirs(product_path_top + "/toolchain")


def mk_app_sdk():
    """
    @description: make appsdk
    ---------
    @param: None
    -------
    @Returns: None
    -------
    """
    exit_code = 0

    deploy_hbrootfs_path = g_env.deploy_appsdk_dir + "/appuser/hbrootfs"
    deploy_rootfs_path = (g_env.deploy_appsdk_dir +
                          "/appuser/rootfs")

    product_deb_dev_path = g_env.product_deb_dir + "/dev-pkg"
    product_deb_toolchain_path = g_env.product_deb_dir + "/toolchain-pkg"
    product_deb_rootfs_path = g_env.product_deb_dir + "/rootfs-pkg"

    product_appuser_path = g_env.product_appsdk_dir + "/appuser"
    product_toolchain_path = g_env.product_appsdk_dir + "/toolchain"
    product_module_sig_path = g_env.product_appsdk_dir + "/module_sig"
    src_readme = g_env.src_sdk_tools_dir + "/README.md"

    mk_appsdk_out_dir(g_env.deploy_appsdk_dir, g_env.product_appsdk_dir)

    # copy hbrootfs
    hbrootfs_deb_files = [
        f for f in os.listdir(product_deb_dev_path)
        if f.endswith(".deb")
    ]

    print("------Process hbrootfs deb pkg------")
    for deb_file in hbrootfs_deb_files:
        deb_file_path = os.path.join(product_deb_dev_path, deb_file)
        # print("process deb pkg: " + deb_file_path)
        cmd = ["dpkg-deb", "-x", deb_file_path, deploy_hbrootfs_path]
        (_, exit_code) = RunCommand(cmd)

    sdk_description = \
        "This is hbrootfs sdk rootfs, arm64"

    appsdk_hbrootfs_name = "hbrootfs-sdk"
    mk_deb_package(deploy_hbrootfs_path,
                   product_appuser_path,
                   appsdk_hbrootfs_name,
                   g_env.sdk_version + "."
                   + datetime.now().date().strftime("%Y%m%d"),
                   g_env.sdk_arch,
                   g_env.vendor,
                   sdk_description)

    # copy rootfs
    rootfs_dev_deb_name = (g_env.rootfs_dev_deb_pkg + "_"
                           + g_env.rootfs_dev_deb_pkg_ver + "_all.deb")
    product_deb_rootfs_path = (product_deb_rootfs_path + "/"
                                     + rootfs_dev_deb_name)

    print("------Process rootfs deb pkg------")
    cmd = ["fakeroot", "dpkg-deb", "-x", product_deb_rootfs_path,
           deploy_rootfs_path]
    (_, exit_code) = RunCommand(cmd)
    cmd = ["cp", "-af", deploy_rootfs_path + "/rootfs-dev/usr",
           deploy_rootfs_path]
    (_, exit_code) = RunCommand(cmd)
    cmd = ["rm", "-rf", deploy_rootfs_path + "/rootfs-dev"]
    (_, exit_code) = RunCommand(cmd)

    sdk_description = \
        "This is rootfs sdk rootfs, lib and include only, bookworm, arm64"
    appsdk_rootfs_name = "rootfs-sdk-bookworm"
    mk_deb_package(deploy_rootfs_path,
                   product_appuser_path,
                   appsdk_rootfs_name,
                   g_env.sdk_version + "."
                   + datetime.now().date().strftime("%Y%m%d"),
                   g_env.sdk_arch,
                   g_env.vendor,
                   sdk_description)

    cmd = ["cp", "-af", src_readme, g_env.product_appsdk_dir]
    (_, exit_code) = RunCommand(cmd)

    # copy toolchain
    file_list = glob.glob(product_deb_toolchain_path + "/*")
    for file_path in file_list:
        print("------Process toolchain deb pkg------")
        cmd = ["cp", "-a", file_path, product_toolchain_path]
        (_, exit_code) = RunCommand(cmd)

    if g_env.target_mode == "release":
        cmd = ["mkdir", "-p", product_module_sig_path]
        (_, exit_code) = RunCommand(cmd)
        cmd = ["cp", "-af",
               g_env.out_dir + "/build/kernel/scripts/sign-file",
               product_module_sig_path]
        (_, exit_code) = RunCommand(cmd)
        cmd = ["cp", "-af", g_env.mod_sig_key_name + ".pem",
               product_module_sig_path]
        (_, exit_code) = RunCommand(cmd)
        cmd = ["cp", "-af", g_env.mod_sig_key_name + ".x509",
               product_module_sig_path]
        (_, exit_code) = RunCommand(cmd)

    # check error
    if exit_code != 0:
        print("AppSDK make error!")
        sys.exit(1)


def git_filter_repo(_module_path, blacklist):
    """
    @description: Remove closed source code and files, and copy the repository to the SDK
    ---------
    @param:
        _module_path: The path of the module relative to the top-level directory
        blacklist: Blacklist file list
    -------
    @Returns: None
    -------
    """
    exit_code = 0
    top = g_env.top
    out = g_env.deploy + "/PlatformSDK"
    out_list = []
    if os.path.exists(out):
        os.system('rm -rf {}'.format(out))
    if isinstance(blacklist, list) and len(blacklist) != 0:
        for black_file in blacklist:
            out_list.append('--path')
            out_list.append(black_file)
        out_list.append('--invert-paths')
    elif isinstance(blacklist, list) and len(blacklist) != 0:
        out_list = []
    else:
        logging.error('blacklist format error!')

    ori_modele_path = top + '/' + _module_path
    out_module_path = out + '/' + _module_path
    cmd = ['git-filter-repo', '--source',
           ori_modele_path, '--target', out_module_path]
    cmd += out_list

    # Delete additional branch information in the target warehouse
    cmd_remove_remotes = ['sed', '-i', '\'/remotes/ d\'', out_module_path + '/.git/packed-refs',
                          out_module_path + '/.git/info/refs',
                          out_module_path + '/.git/filter-repo/ref-map', ]

    cmd_remove_tags = ['sed', '-i', '\'/tags/ d\'', out_module_path + '/.git/packed-refs',
                       out_module_path + '/.git/info/refs',
                       out_module_path + '/.git/filter-repo/ref-map', ]

    try:
        # Get the branch information of the original repository
        ori_repo = Repo(ori_modele_path)
        ori_branch = ori_repo.active_branch
        # Establish target repository
        out_repo = Repo(out_module_path)
        # run git-filter-repo
        (_, exit_code) = RunCommand(cmd)
        # switch branch
        out_repo.git.checkout(ori_branch)
        # remove extra branch information
        (_, exit_code) = RunCommand(cmd_remove_remotes)
        (_, exit_code) = RunCommand(cmd_remove_tags)
    except Exception as r:
        logging.error('[git error]' + r)


def get_exclude_files():
    """
    @description: Get exclude files from sdk_config.
    ---------
    @param: None
    -------
    @Returns:
        A tuple of blacklist.
    -------
    """
    blacklist = []
    with open(g_env.sdk_config, 'r') as f:
        json_data = json.load(f)
    for item in json_data['blacklist']:
        blacklist.append(os.path.expandvars(item))
    return blacklist


def mk_platform_sdk():
    """
    @description: make platform SDK
    ---------
    @param: None
    -------
    @Returns: None
    -------
    """
    # Debug in default mode when making SDK. If not, exit
    if g_env.target_mode != "debug":
        logging.error('Please switch to SDK debug mode')
        sys.exit()

    if os.path.exists(g_env.product_platformsdk_dir):
        os.system('rm -rf {}'.format(g_env.product_platformsdk_dir))
    os.makedirs(g_env.product_platformsdk_dir)

    platformsdk_top = g_env.top + "/*"
    platformsdk_path = g_env.product_platformsdk_dir + "/PlatformSDK.7z"

    exclude_dirs = []
    exclude_dirs = get_exclude_files()
    cmd = ["7za", "a", "-t7z", "-mx1", "-r",
           platformsdk_path, platformsdk_top]
    for exclude_dir in exclude_dirs:
        cmd.append(f"-xr!{exclude_dir}")
    (_, exit_code) = RunCommand(cmd)
    if exit_code != 0:
        print("PlatformSDK make error!")
        sys.exit(1)


if __name__ == '__main__':
    if len(sys.argv) == 1:
        mk_app_sdk()
        mk_platform_sdk()
    elif sys.argv[1] == "appsdk":
        mk_app_sdk()
    elif sys.argv[1] == "platformsdk":
        mk_platform_sdk()
