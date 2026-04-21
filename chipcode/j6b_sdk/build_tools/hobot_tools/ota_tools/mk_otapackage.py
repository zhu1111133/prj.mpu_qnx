#!/usr/bin/env python3
import json
import os
import sys
import copy
import zipfile
import logging
import argparse
import shutil
import hashlib
import traceback
import subprocess
import tarfile
import zstandard as zstd

from parse_env import env_setup
from paral_build import paral

class HBOTAError(Exception):
    """Application-specific errors.

    These errors represent issues for which a stack-trace should not be
    presented.

    Attributes:
      message: Error message.
    """

    def __init__(self, message):
        Exception.__init__(self, message)


def run_shell(pkg, cmdline, shell_flg=False):
    pkg.info("{}".format(cmdline))
    done_proc = subprocess.run(
        cmdline, shell=shell_flg, stdout=pkg.log_fd, stderr=pkg.log_fd)
    if done_proc.returncode != 0:
        pkg.error(f"{cmdline} run failed")
        raise ValueError(
            f"\"{cmdline}\" run failed, returncode \
                {done_proc.returncode}".replace('\t', '    ')
            .replace('  ', ''))
    return done_proc


def cal_md5_file_by_chunk(file_path, chunk_size=32 * 1024 * 1024):  # 32MB
    md5_hash = hashlib.md5()

    with open(file_path, 'rb') as f:
        while True:
            chunk = f.read(chunk_size)
            if not chunk:
                break
            md5_hash.update(chunk)

    return md5_hash.hexdigest()


def get_file_md5(file_path, withsign=False):
    if (withsign is True):
        buf = open(file_path, 'rb').read()
        total_len = len(buf)
        chunk_size = 2 * 1024 * 1024
        signature_length = 2 * 1024
        cur_pos = 0
        new_buffer = b''
        while cur_pos < total_len:
            if (total_len - cur_pos) < chunk_size + signature_length:
                data_chunk = buf[cur_pos:-(signature_length)]
                new_buffer += data_chunk
                break
            else:
                data_chunk = buf[cur_pos:cur_pos + chunk_size]
                cur_pos += chunk_size + signature_length
                new_buffer += data_chunk
        return hashlib.md5(new_buffer).hexdigest()
    else:
        return cal_md5_file_by_chunk(file_path)


def get_old_sys_version(old_dir):
    old_data_file = old_dir + "/data.json"
    if not os.path.isfile(old_data_file):
        print("Invalid package, cannot find data.json")
        sys.exit(-1)
    with open(old_data_file, 'r') as f:
        old_data = json.load(f)
    return old_data['sys_version']


def compress_zip(out_file, files_list):
    """
    @description: Compress the file to zip
    ---------
    @param:
        out_file: out zip file
        files_list: list of files to be compressed
    -------
    @Returns:
    -------
    """
    with zipfile.ZipFile(out_file, "w", zipfile.ZIP_DEFLATED) as zf:
        if isinstance(files_list, list):
            for _file in files_list:
                if os.path.isfile(_file):
                    zf.write(_file, _file[_file.rfind("/") + 1:])
                elif os.path.isdir(_file):
                    if _file.endswith('/'):
                        base_name = os.path.basename(os.path.dirname(_file))
                    else:
                        base_name = os.path.basename(_file)
                    for root, _, files in os.walk(_file):
                        relative_root = '' if root == _file else root.replace(
                            _file, '') + os.sep
                        relative_root = base_name + '/' + relative_root
                        for filename in files:
                            zf.write(os.path.join(root, filename),
                                     relative_root + filename)
                else:
                    logging.error("compress failed, ", _file, " not found")
                    sys.exit()
        else:
            if not os.path.isfile(files_list):
                logging.error("compress failed, ", files_list, " not found")
                sys.exit()
            zf.write(files_list, files_list[files_list.rfind("/") + 1:])


def compress_tar(out_file, files_list):
    """
    @description: Compress files or directories into a .tar archive.
    ---------
    @param:
        out_file: The name of the output .tar file
        files_list: A list of files and directories to be compressed
    -------
    @Returns:
    -------
    None
    """
    with tarfile.open(out_file, "w") as tar:
        if not isinstance(files_list, list):
            if os.path.isfile(files_list):
                tar.add(files_list, arcname=os.path.basename(files_list))
            else:
                logging.error(f"compress failed, {files_list} not found")
                sys.exit(-1)
            return

        for _file in files_list:
            if os.path.isfile(_file):
                tar.add(_file, arcname=os.path.basename(_file))
                continue
            elif not os.path.isdir(_file):
                continue
            for root, dirs, files in os.walk(_file):
                for filename in files:
                    arcname1 = os.path.join(os.path.relpath(root, _file),
                                            filename)
                    tar.add(os.path.join(root, filename),
                            arcname=arcname1)


def compress_zst(in_file, out_file):
    if not os.path.exists(in_file):
        logging.error("{} not exist")
        sys.exit(-1)

    with open(in_file, 'rb') as img_file:
        with open(out_file, 'wb') as zst_file:
            compressor = zstd.ZstdCompressor()
            compressor.copy_stream(img_file, zst_file)


def uncompress_zip(pkg, ori_file, out_dir):
    try:
        command = ['unzip', '-o', ori_file, '-d', out_dir]
        if run_shell(pkg, command).returncode != 0:
            logging.error("unzip failed")
            sys.exit(-1)
    except Exception as e:
        logging.error(f"pkg {ori_file} uncompress failed {e}")
        sys.exit(-1)


def uncompress_tar(pkg, ori_file, out_dir):
    try:
        command = ['tar', '-xf', ori_file, '-C', out_dir]
        if run_shell(pkg, command).returncode != 0:
            logging.error("tar unzip failed")
            sys.exit(-1)
    except Exception as e:
        logging.error(f"pkg {ori_file} uncompress failed {e}")
        sys.exit(-1)


def uncompress_zst(pkg, in_file, out_file):
    if not os.path.exists(in_file):
        logging.error("{} not exist".format(in_file))
        sys.exit(-1)

    with open(in_file, 'rb') as compressed:
        dctx = zstd.ZstdDecompressor()
        with open(out_file, 'wb') as destination:
            dctx.copy_stream(compressed, destination)

class hb_ota_build(paral):
    # thread entry is action() in paral build class
    def __init__(self, cmd, ota_conf="${OTA_CONFIG_FILE}"):
        ota_conf = os.path.expandvars(ota_conf)
        if not os.path.isfile(ota_conf):
            logging.error(f"ota config file {ota_conf} not exits")
            sys.exit(-1)

        with open(ota_conf, "r") as f:
            conf = json.load(f)

        self.env = env_setup(conf["config"])
        if self.env["compress_type"] not in self.env["compress_suffix"].keys():
            self.env["compress_type"] = "zip"

        os.makedirs(self.env["out_dir"], exist_ok=True)
        # part img
        with open(os.path.expandvars(self.env["part_info"]), "r") as f:
            self.part_info = json.load(f)

        # parse part info and get all pkgs
        self.sets = self.parse_conf(conf)

        pkg_cmd = cmd["pkgs"]
        pkg_set = {}
        if pkg_cmd in conf["group"].keys():
            for key in conf["group"][pkg_cmd]:  # build pkgname by group
                pkg_set[key] = self.sets[key]
        elif pkg_cmd in self.sets.keys():  # just build one ota pkg by pkgname
            pkg_set[pkg_cmd] = self.sets[pkg_cmd]
        else:  # for build one part ota pkg
            if pkg_cmd.endswith("_pkg"):
                part_name = pkg_cmd[:-len("_pkg")]
                pkg_set[pkg_cmd] = copy.deepcopy(self.sets["module_pkg"])
            elif pkg_cmd.endswith("_pkg_inc"):
                part_name = pkg_cmd[:-len("_pkg_inc")]
                pkg_set[pkg_cmd] = copy.deepcopy(self.sets["module_pkg_inc"])
            else:
                logging.error("invalid module {}".format(pkg_cmd))
                sys.exit(-1)

            self.parse_module(pkg_set[pkg_cmd], part_name)
            pkg_set[pkg_cmd]["name"] = pkg_cmd
            pkg_set[pkg_cmd]["part_name"] = part_name

        # check cmd and set parameter from input
        self.check_cmd(pkg_set, cmd)
        self.dump_config(pkg_set)
        super().__init__("all", pkg_set)

    def dump_config(self, pkg_set):
        # dump all pkgs for debug
        out_file = self.env["out_dir"] + "/pkgs.json"
        with open(out_file, "w") as f:
            json.dump(self.sets, f, indent=4)

        # dump pkgs that will pack
        out_file = self.env["out_dir"] + "/pkg_cur.json"
        with open(out_file, "w") as f:
            json.dump(pkg_set, f, indent=4)

    def parse_module(self, pkg, part_name):
        part_ok = False
        # check part_name is valid
        for key, attr in self.part_info.items():
            if key in ["global"]:
                continue
            for name, part in attr.items():
                if part_name == part["base_name"]:
                    part_ok = True
                    break
            if part_ok:
                break

        if not part_ok:
            logging.error(f"invalid part name {part_name}")
            sys.exit(-1)

        # replace {part_name} in part pkg to real part_name
        for key in pkg.keys():
            attr = pkg[key]
            if isinstance(attr, str):
                pkg[key] = attr.replace("{part_name}", part_name)
            elif isinstance(attr, list):
                l1 = []
                for it in attr:
                    l1.append(it.replace("{part_name}", part_name))
                pkg[key] = l1

    def check_cmd(self, pkg_set, cmd):
        for pkey, pkg in pkg_set.items():
            for key, attr in pkg.items():
                if attr in ["[input]"]:
                    if not cmd.get(key, None):
                        logging.error("pkg {} need args {}\
                                      ".format(pkg["name"], key))
                        sys.exit(-1)
            for key, attr in cmd.items():
                if key not in pkg.keys():
                    continue
                pkg[key] = attr
            if pkey in ["repack"]:
                pkg["prepare_dir"] = pkg["image_dir"]

    def parse_conf(self, conf):
        tmp_node = conf["tmp_node"]

        pkg_suffix = self.env["compress_suffix"][self.env["compress_type"]][0]
        pkg_set = {}
        for key, mod in conf["modules"].items():
            pkg = copy.deepcopy(tmp_node)
            pkg["name"] = key
            for akey, attr in mod.items():
                pkg[akey] = attr
            pkg["prepare_dir"] = self.env["prepare_dir"] + pkg["prepare_dir"]
            pkg["old_dir"] = self.env["prepare_dir"] + pkg["old_dir"]

            if pkg["image_dir"] != "[input]":
                if pkg["inc"]:  # inc pkg get img from unpack
                    pkg["image_dir"] = pkg["prepare_dir"]
                else:
                    pkg["image_dir"] = self.env["image_dir"] + \
                                       pkg["image_dir"]
            pkg["out"] = self.env["out_dir"] + pkg["out"]
            if key not in ["unpack"]:
                pkg["out"] += pkg_suffix
            pkg["data"]['antirollbackUpdate_host'] =\
                self.part_info['global']['antirollbackUpdate_host']
            pkg["data"]['antirollbackUpdate_hsm'] =\
                self.part_info['global']['antirollbackUpdate_hsm']
            pkg["data"]['backup_dir'] =\
                self.part_info['global']['backup_dir']
            if not pkg["inc"] and not pkg["repack"]:
                pkg["data"]['sys_version'] = \
                    self.part_info['global']['sys_version']
            pkg["data"]['ab_sync'] = self.part_info['global']['ab_sync']
            pkg["data"]['update_partition'] = []
            pkg["data"]['nor_sign'] = pkg["is_secure"]
            if pkg.get("non_pcv", False):
                pkg["data"]['non_pcv'] = pkg.get("non_pcv", False)
            pkg["data"]['partition_info'] = {}

            pkg_set[key] = pkg

        return pkg_set

    # thread pkg entry
    def action(self, pkg, operate=None) -> int:
        if pkg["name"] in ["unpack"]:
            self.unpack(pkg, pkg["ota_pkg"], pkg["out"])
            return 0

        if os.path.isfile(pkg["image_dir"]):
            pkg["image_dir"] = os.path.dirname(pkg["image_dir"])

        os.makedirs(pkg["prepare_dir"], exist_ok=True)
        if pkg["inc"]:  # unpack old pkg and new pkg first for inc pkg
            self.unpack(pkg, pkg["old_pkg"], pkg["old_dir"])
            self.unpack(pkg, pkg["ota_pkg"], pkg["prepare_dir"])
            self.env["compress_dir"] = pkg["prepare_dir"]
        else:
            if os.path.isfile(pkg["out"]):
                os.remove(pkg["out"])
            out_dir = os.path.dirname(pkg["out"])
            os.makedirs(out_dir, exist_ok=True)

        if pkg["raw_dir"] != "":
            self.mk_img(pkg, pkg["raw_dir"], pkg["prepare_dir"])

        # start make ota pkg
        self.mk_ota_pkg(pkg)
        return 0

    def mk_img(self, pkg, raw_dir, out_dir):
        if not os.path.isdir(raw_dir):
            pkg.error(f"{raw_dir} is not exists")
            sys.exit(-1)
        if not os.path.isdir(out_dir):
            os.makedirs(out_dir)
        part_size = 0

        part_name = pkg["part_name"]
        for _, m in enumerate(self.env["medium"]):
            for key, part in self.part_info[m].items():
                if part['base_name'] == part_name:
                    part_size = part['size']
                    break
        if part_size == 0:
            pkg.error(f"partition name {part_name} is not exists")
            sys.exit(-1)
        out_img = os.path.join(out_dir, part_name + ".img")
        mk_img_cmd = ['make_ext4fs', '-l', str(part_size), '-L', part_name,
                      out_img, raw_dir]
        if run_shell(pkg, mk_img_cmd).returncode != 0:
            pkg.error(f"make {out_img} failed")
            sys.exit(-1)
        repair_img_cmd = ['fsck.ext4', '-fy', out_img, ' > /dev/null 2>&1']
        os.system(' '.join(repair_img_cmd))
        check_repair_cmd = ['fsck.ext4', '-nf', out_img]
        if run_shell(pkg, check_repair_cmd).returncode != 0:
            pkg.error(f"check repair {out_img} failed")
            sys.exit(-1)

    def unpack(self, pkg, ota_pkg, out_dir):
        pkg.info("{} -> {}".format(ota_pkg, out_dir))

        if not os.path.isfile(ota_pkg):
            pkg.error(f"package {ota_pkg} not exits")
            sys.exit(-1)

        if os.path.isdir(out_dir):
            shutil.rmtree(out_dir)
        os.makedirs(out_dir, exist_ok=True)

        if self.env["compress_type"] in ["tar"]:
            uncompress_tar(pkg, ota_pkg, out_dir)
            suffix = self.env["compress_suffix"][self.env["compress_type"]][1]
            for root, dirs, files in os.walk(out_dir):
                for file in files:
                    if not file.endswith(suffix):
                        continue
                    img_file = out_dir + "/" + file
                    uncompress_zst(pkg, img_file, img_file[:-len(suffix)])
        else:
            uncompress_zip(pkg, ota_pkg, out_dir)

    def get_diff_img(self, pkg, old_img, new_img, inc_img):
        diff_tool = self.env["diffpatch_dir"] + "/hdiffz"
        patch_tool = self.env["diffpatch_dir"] + "/hpatchz"
        if not os.path.isfile(diff_tool) or not os.path.isfile(patch_tool):
            logging.error(
                f"diff_patch tools dir {self.diffpatch_dir} is not exists")
            sys.exit(-1)
        diff_cmd = [diff_tool, old_img, new_img, inc_img, "-s-1k"]
        if run_shell(pkg, diff_cmd).returncode != 0:
            print(f"diff {old_img} and {new_img} failed")
            sys.exit(-1)

        check_img = os.path.dirname(
            inc_img) + "/check_" + os.path.basename(old_img)
        if os.path.isfile(check_img):
            os.remove(check_img)
        patch_cmd = [patch_tool, old_img, inc_img, check_img]
        if run_shell(pkg, patch_cmd).returncode != 0 or \
                get_file_md5(new_img) != get_file_md5(check_img):
            print(f"patch {old_img} and {inc_img} failed")
            sys.exit(-1)

    def add_part_info(self, pkg, part):
        suffix = self.env["compress_suffix"][self.env["compress_type"]][1]

        if part["out"] in ["empty"]:
            return None, None
        if part["nose_support"]:
            if pkg["is_secure"] and not part["secure"]:
                return None, None
            if not pkg["is_secure"] and part["secure"]:
                return None, None

        # only nor part secure img have special ota signed name
        if pkg["is_secure"] and part["medium"] in ["nor"]:
            with_sign = True
            out_img = part["out"][:-len(".img")] + "_signed.img"
            img_name = os.path.basename(out_img)
            if pkg["inc"]:
                out_img = pkg["image_dir"] + "/" + img_name
            else:  # secure ota put img in ota_signed_img
                out_img = pkg["image_dir"] + "/" +\
                          pkg["medium_dir"]["nor"] + "/" + img_name
                if not os.path.isfile(out_img):
                    out_img = pkg["image_dir"] + "/" + img_name

            # repack and inc pkg only pack img they have
            if pkg["repack"] or pkg["inc"]:
                if not os.path.isfile(out_img):
                    return None, None
            imgsize = os.path.getsize(out_img)
            imgsize -= ((imgsize // (2*1024*1024 + 2*1024 + 1) + 1)
                        * (2*1024))
            if part["multi_img"]:  # for part like MCU
                imgname = part["base_name"]
                if part["multi_key"]:
                    imgname += "_${board_name}%s_signed.img"
                else:
                    imgname += "_${board_name}_signed.img"
            elif part["multi_key"] or part["life_img"]:
                imgname = part["base_name"]
                imgname += "%s_signed.img"
            else:
                imgname = img_name
        else:
            with_sign = False
            out_img = part["out"]
            img_name = os.path.basename(out_img)
            out_img = pkg["image_dir"] + "/" + img_name
            if pkg["repack"] or pkg["inc"]:
                if not os.path.isfile(out_img):
                    return None, None
            imgsize = os.path.getsize(out_img)

            if part["multi_img"]:
                imgname = part["base_name"]
                if part["nose_support"]:
                    imgname += "_${board_name}_nose.img"
                else:
                    if part["multi_key"]:
                        imgname += "_${board_name}%s.img"
                    else:
                        imgname += "_${board_name}.img"
            elif part["multi_key"] or part["life_img"]:
                imgname = part["base_name"]
                imgname += "%s.img"
            else:
                imgname = img_name

        if pkg["upgrade_method"]:
            ota_update_mode = pkg["upgrade_method"]
        elif pkg["inc"] and part["size"] > 1024 * 1024 * 10:
            ota_update_mode = "image_diff"
        else:
            ota_update_mode = part['ota_update_mode']
        pbase_name = part["base_name"]
        # this is for multi img part like mcu and keyimage
        if pbase_name not in pkg["data"]["update_partition"]:
            part_info = {}
            part_info["md5sum"] = {}        # [old, new] if inc pkg
            part_info["md5_scope"] = {}     # [old, new] if inc pkg
            part_info["medium"] = part['medium']
            part_info["part_type"] = part['part_type']
            part_info["have_anti_ver"] = part['have_anti_ver']
            part_info["upgrade_method"] = ota_update_mode
            part_info["imgname"] = imgname + suffix
            pkg["data"]["partition_info"][pbase_name] = part_info
            pkg["data"]["update_partition"].append(pbase_name)
        else:
            part_info = pkg["data"]["partition_info"][pbase_name]

        if pkg["inc"] and ota_update_mode == "image_diff" \
           and part_info["medium"] != 'nor':
            old_img = pkg["old_dir"] + "/" + img_name
            part_img = pkg["prepare_dir"] + "/" + img_name
            old_img_name = "old_" + part["base_name"] + "_inc.img" + suffix
            new_img_name = part["base_name"] + "_inc.img" + suffix
            part_info["imgname"] = part['base_name'] + '_inc.img' + suffix
            part_info["md5sum"][old_img_name] = get_file_md5(old_img)
            part_info["md5sum"][new_img_name] = get_file_md5(part_img)
            part_info["md5_scope"][old_img_name] = os.path.getsize(old_img)
            part_info["md5_scope"][new_img_name] = os.path.getsize(part_img)
            diff_img = pkg["prepare_dir"] + "/" + part['base_name'] + \
                "_inc.img"
            self.get_diff_img(pkg, old_img, part_img, diff_img)
            out_img = diff_img + suffix
            if self.env["compress_type"] in ["tar"]:
                compress_zst(diff_img, out_img)
            imgsize = os.path.getsize(diff_img)
        else:
            img_name += suffix
            part_info["md5_scope"][img_name] = imgsize
            part_info["md5sum"][img_name] = get_file_md5(out_img, with_sign)
            pkg.info("ota img {} md5 {}\
                ".format(out_img, part_info["md5sum"][img_name]))
            if self.env["compress_type"] in ["tar"]:
                out_img = self.env["compress_dir"] + "/" + img_name

        return out_img, imgsize

    def update_inc_flag(self, pkg):
        if not pkg["inc"]:
            return
        old_data_json = pkg["old_dir"] + "/" + pkg["data_json"]
        with open(old_data_json, "r") as f:
            old_data = json.load(f)

        for key in self.env["inc_sync"]:
            pkg["data"][key] = old_data[key]

    def update_gpt_conf(self, pkg, gpt_file):
        if not len(pkg["gpt_baclk_list"]):
            return

        with open(gpt_file, 'r') as f:
            lines = f.readlines()

        for part in pkg["gpt_baclk_list"]:
            lines = [line for line in lines if part not in line]

        with open(gpt_file, 'w') as f:
            f.writelines(lines)

    def gen_data_conf_and_add_img(self, pkg):
        """
        @description: Generate warning information file
        ---------
        @param:
            pkg: ota pkg module
        -------
        @Returns: None
        -------
        """
        file_list = []
        if pkg["repack"] or pkg["inc"]:
            partition_file = pkg["prepare_dir"] + "/" + \
                             os.path.basename(self.env["partition_file"])
        else:
            partition_file = self.env["partition_file"]

        if not os.path.isfile(partition_file):
            pkg.error(f"partition file {partition_file} not exist")
            sys.exit(-1)

        ota_data = pkg["prepare_dir"] + "/" + pkg["data_json"]
        gpt_file = pkg["prepare_dir"] + "/" + os.path.basename(partition_file)
        if partition_file != gpt_file:
            shutil.copyfile(partition_file, gpt_file)
        file_list.append(gpt_file)
        file_list.append(ota_data)
        all_img_size = 0
        for _, m in enumerate(self.env["medium"]):
            for part_name, part in self.part_info[m].items():
                # only add part in white_list if white_list is not empty
                if len(pkg["white_list"]) and \
                   part["base_name"] not in pkg["white_list"]:
                    continue
                # pass part in black list and black medium
                if part["base_name"] in pkg["black_list"] or \
                   part["medium"] in pkg["black_medium"]:
                    continue
                file, size = self.add_part_info(pkg, part)
                if file and not pkg["noimg"]:
                    file_list.append(file)
                    all_img_size += size
        file_list.append(self.env["ota_process"])
        pkg["data"]["size"] = all_img_size
        # dump data.json
        with open(ota_data, 'w') as f:
            json.dump(pkg["data"], f, indent=4)

        # del part info from gpt.conf if in gpt_black_list
        self.update_gpt_conf(pkg, gpt_file)

        return file_list

    def run_cmd(self, pkg, cmd_list):
        if not cmd_list or len(cmd_list) == 0:
            return

        img = pkg["out"]
        if not os.path.isfile(img):
            sys.exit(-1)

        for cmd in cmd_list:
            cmd = cmd.replace("{out_img}", img)
            run_shell(pkg, cmd, True)

    def mk_ota_pkg(self, pkg):
        # sync data json from old pkg
        self.update_inc_flag(pkg)

        compress_file_list = self.gen_data_conf_and_add_img(pkg)

        pkg_info = '\n'
        for c_file in compress_file_list:
            pkg_info += f"\t adding: {os.path.basename(c_file)}\n"
        pkg.info(pkg_info)

        if self.env["compress_type"] in ["tar"]:
            compress_tar(pkg["out"], compress_file_list)
        else:
            compress_zip(pkg["out"], compress_file_list)

        self.run_cmd(pkg, pkg["post_cmd"])


def main(argv):
    try:
        cmd = {"pkgs": "all"}
        cmd["pkgs"] = argv[1]  # args[1] is pkgs name, other is cmdline
        for para, val in zip(argv[2::2], argv[3::2]):
            if not para.startswith("--"):
                logging.error("param error")
                sys.exit(-1)
            cmd[para[2:]] = val
        ota_pkg = hb_ota_build(cmd)
        ota_pkg()
    except (BaseException, Exception) as e:
        logging.error(e)
        logging.error(e.__traceback__.tb_frame.f_globals["__file__"])
        logging.error(e.__traceback__.tb_lineno)
        traceback.print_exc()
        if os.path.isfile(os.getenv('OUTPUT_LOG_DIR') +
                          "/ota.log"):
            with open(os.getenv('OUTPUT_LOG_DIR') + "/ota.log",
                      'r') as f:
                print(f.read())
        sys.exit(-1)

if __name__ == '__main__':
    ota_log = os.getenv('OUTPUT_LOG_DIR') + "/ota.log"
    if os.path.isfile(ota_log):
        os.remove(ota_log)
    logging.basicConfig(level=logging.INFO,
                        filename=ota_log,
                        filemode="a",
                        format="%(asctime)s - %(filename)s - %(funcName)s \
- %(levelname)s - %(message)s")
    main(sys.argv)
