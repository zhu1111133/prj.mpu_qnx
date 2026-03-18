#!/usr/bin/env python3
import getopt
import os
import sys
import logging
import subprocess
import progressbar
import signal
import shutil
import fnmatch
import json
import copy
import traceback

from gen_gpt import creat_gpt_img
from core_utils import is_newer
from parse_env import env_setup
from paral_build import paral

MAX_BUFFER_100M = 100 * 1024 * 1024

def usage():
    print("Usage: partitions.py -m <part_name>")
    print("part_name=uboot_*, boot_*, disk ... etc.")
    print("(e.g.) make disk.img, run \"partitions.py -m disk\"")


def run_shell(mod, cmdline, ignored_warning=False):
    mod.info(f"CMD: \"{cmdline}\"")
    if ignored_warning:
        log_err_fd = mod.log_fd
    else:
        log_err_fd = mod.log_err_fd
    done_proc = subprocess.run(
        cmdline, shell=True, stdout=mod.log_fd, stderr=log_err_fd)
    if done_proc.returncode != 0:
        mod.error(f"{cmdline} run failed")
        raise ValueError(
            f"\"{cmdline}\" run failed, returncode \
                {done_proc.returncode}".replace('\t', '    ')
            .replace('  ', ''))
    return done_proc


def fill_img(f, fill_len):
    """
    @description: Fill the image with 0 or 1
    ---------
    @param:
        f: File handle;
        fill_len: fill length;
    -------
    @Returns: None
    -------
    """
    cur_pos = f.tell()
    f.seek(cur_pos + fill_len - 1)
    f.write(b'\x00')
    f.truncate()

g_env = env_setup()


def is_update_image(mod, components, out_img):
    if not components:
        mod.warning("part image {} is empty".format(mod["name"]))
        return False

    update_flag = False
    # part image and components image generation time,
    # if components image is newer than part image, update part image
    for sub_img in components:
        sub_img_path = os.path.expandvars(sub_img.split(':')[0])
        if (not os.path.exists(sub_img_path) or
            (os.path.isfile(sub_img_path) and os.path.isfile(out_img) and
             is_newer(out_img, sub_img_path))):
            continue
        else:
            update_flag = True
            break

    # not update part image, return
    if not update_flag:
        return update_flag

    # update part image
    if os.path.isfile(out_img):
        os.remove(out_img)

    return update_flag


class pack_img(paral):
    def __init__(self, modname, conf=None):
        super().__init__(modname, conf)
        with open(g_env["out_gpt_config"], "r") as f:
            self.g_conf = json.load(f)

        with open(g_env["out_gpt_recovery_config"], "r") as f:
            self.g_r_conf = json.load(f)
        return

    def run_cmd(self, mod, cmd_list, img=""):
        if not cmd_list or len(cmd_list) == 0:
            return

        for command in cmd_list:
            # config point to config file
            cmd = command.replace("{part_conf}", mod["config"])
            if isinstance(img, list):
                for out_img in img:
                    cmd1 = cmd.replace("{out_img}", out_img)
                    run_shell(mod, cmd1)
            else:
                cmd = cmd.replace("{out_img}", img)
                run_shell(mod, cmd)

    # img pack entry
    def action(self, mod, operate) -> int:
        if mod["type"] in ["gpt"]:
            self.make_gpt(mod)
        elif mod["type"] in ["disk"]:
            self.make_disk_img(mod)
        elif mod["type"] in ["img"]:
            self.make_img(mod)

        self.run_cmd(mod, mod["post_cmd"], mod["out"])

        return 0

    def load_part_conf(self, mod):
        with open(mod["config"], "r") as f:
            part_conf = json.load(f)
        return part_conf

    def make_gpt(self, mod):
        mod.info("start make gpt -> {}".format(mod["name"]))
        gpt_conf = self.load_part_conf(mod)

        creat_gpt_img(gpt_conf, mod["out"][0], mod["out"][1],
                      g_env["blk_sz"][mod["medium"]])
        mod.info("make gpt -> {} success".format(mod["name"]))

    def make_img(self, mod):
        mod.info("start make img -> {}".format(mod["name"]))

        part_conf = self.load_part_conf(mod)
        if mod["out"] in ["empty"] or part_conf["make_by_other"]:
            mod.info("{} have not img or make by other".format(mod["name"]))
            return
        
        # Run pre_cmd (signing commands from JSON).
        # KMS-signed partitions (bl31, optee, uboot, acore_cfg, vbmeta) have
        # make_by_other:true so they return above and never reach this call.
        self.run_cmd(mod, part_conf['pre_cmd'])

        # --- KMS safety net: belt-and-suspenders guard against gen_img_raw overwrite ---
        # Primary protection is make_by_other:true in sub_config_kms/*.json (which already
        # caused an early return above). This secondary check catches any partition that
        # somehow bypasses make_by_other. Uses base_name (e.g. 'bl31') not mod.name
        # (e.g. 'bl31_a') because AB expansion adds the _a/_b suffix at runtime.
        _kms_enabled = os.getenv('PART_BUILD_WITH_KMS_KEYS', 'n') == 'y'
        _kms_signed_base_names = {
            'bl31', 'bl31_r',
            'optee', 'optee_r',
            'uboot', 'uboot_r',
            'acore_cfg', 'acore_cfg_r',
            'vbmeta', 'vbmeta_r',
        }
        _base_name = part_conf.get('base_name', '')
        if _kms_enabled and _base_name in _kms_signed_base_names:
            mod.info("[KMS] Safety-net: skipping gen_img_raw for {} (base={}) - preserving KMS-signed image"
                     .format(mod["name"], _base_name))
            self.run_cmd(mod, part_conf.get('post_cmd', []), mod["out"])
            mod.info("make img -> {} success (KMS mode)".format(mod["name"]))
            return
        # --- end KMS safety net ---

        if part_conf["fs_type"] in ["none", "None", None]:
            self.gen_img_raw(mod, part_conf)
        elif part_conf["fs_type"] in ["ext4", "fat16"]:
            self.gen_img_fs(mod, part_conf)
        else:
            raise BaseException("unsupport file system type{}"
                                .format(part_conf["fs_type"]))

        self.run_cmd(mod, part_conf['post_cmd'], mod["out"])

        out_img_size = os.path.getsize(mod["out"])
        if out_img_size > part_conf['size']:
            mod.error("{} size {} is larger then part size {} \
                          ".format(mod["out"], out_img_size,
                                   part_conf['size']))
            sys.exit(-1)

        mod.info("make img -> {} success".format(mod["name"]))

    def make_disk_img(self, mod):
        mod.info("start make disk img -> {}".format(mod["name"]))

        os.makedirs(os.path.dirname(mod["out"]), exist_ok=True)
        disk_img = mod["out"]

        if os.path.isfile(disk_img):
            os.remove(disk_img)

        # for mcu raw_img_list
        if "base" in mod.keys():
            if not os.path.isfile(mod["base"]):
                mod.error(f"{mod['base']} not exist")
                sys.exit(-1)

            mod.info("base img {}".format(mod["base"]))
            shutil.copyfile(mod["base"], disk_img)
            disk_f = open(disk_img, 'rb+')
            for mod_name in mod["base_diff"]:
                dmod = self.conf[mod_name]
                mod.info("diff img {} {}".format(mod_name, dmod["out"]))
                d_part = self.load_part_conf(dmod)
                disk_f.seek(d_part["start"])
                file_size = os.path.getsize(dmod["out"])
                padding_data = b'\x00' * (d_part['size'] - file_size)
                with open(dmod["out"], 'rb') as f:
                    date_to_write = f.read() + padding_data
                    # back diff img like mcu_a and mcu_b
                    if not d_part["bak_diff"] and \
                            d_part["part_type"] in ["BAK", "AB"]:
                        date_to_write += date_to_write
                    disk_f.write(date_to_write)
            disk_f.close()
            mod.info("make disk img -> {} success".format(mod["name"]))
            return

        boot_img = mod["boot"]
        disk_conf = self.load_part_conf(mod)

        disk_f = open(disk_img, 'wb')
        with open(boot_img, 'rb') as f:
            disk_f.write(f.read())
        # for normal img
        part_no = 1
        for part_name, part_conf in disk_conf.items():
            if part_no != part_conf["part_num"]:
                mod.error("{}: part number {}: {} error"
                          .format(part_name, part_no, part_conf["part_num"]))
                sys.exit(1)
            if part_name in self.conf.keys():
                sub_mod_name = part_name
            elif part_name.endswith("_b"):
                sub_mod_name = part_name[:-len("_b")] + "_a"
            elif part_name.endswith("_bak"):
                sub_mod_name = part_name[:-len("_bak")]

            if sub_mod_name not in self.conf.keys():
                mod.error("mod {} not build".format(sub_mod_name))
                sys.exit(1)

            sub_mod = self.conf[sub_mod_name]
            if part_conf["life_img"]:
                life_suffix = g_env["life_suffix"][g_env["life_level"]]
                sub_mod_name = sub_mod_name + life_suffix
                if sub_mod_name not in self.conf.keys():
                    mod.error("mod {} not build".format(sub_mod_name))
                    sys.exit(1)
                sub_mod = self.conf[sub_mod_name]
            sub_img = sub_mod["out"]
            mod.info("sub {} img {}".format(sub_mod_name, sub_img))
            disk_f.seek(part_conf["start"])
            if sub_mod["out"] in ["empty"]:
                fill_img(disk_f, part_conf['size'])
                part_no += 1
                continue
            if not os.path.isfile(sub_img):
                mod.error("img {} not exist !".format(sub_img))
                sys.exit(1)
            with open(sub_img, 'rb') as f:
                while True:
                    buf = f.read(MAX_BUFFER_100M)
                    if not buf:
                        break
                    disk_f.write(buf)
            part_no += 1

        mod.info("make disk img -> {} success".format(mod["name"]))

    def gen_img_raw(self, mod, part_conf):
        """
        @description: make raw images
        ---------
        @param:
            part_name: part name
            part_conf: part attribute
            components_type: components type
        -------
        @Returns: None
        -------
        """
        if not part_conf["components"] or not len(part_conf["components"]):
            return
        out_img = mod["out"]
        part_name = mod["name"]

        if os.path.isfile(out_img) and part_conf['medium'] == "nor":
            os.remove(out_img)
        if not is_update_image(mod, part_conf["components"], out_img):
            mod.info(f"part image {part_name} not update")
            return
    
        with open(out_img, "wb") as f_out:
            offset = 0
            for sub_img in part_conf["components"]:
                sub_img_path = os.path.expandvars(sub_img.split(':')[0])
                sub_img_size = int(sub_img.split(':')[1])
                if not os.path.isfile(sub_img_path):
                    mod.error("{} not exist".format(sub_img_path))
                    sys.exit(-1)
                with open(sub_img_path, "rb") as f_in:
                    f_out.seek(offset)
                    f_out.write(f_in.read())
                offset += sub_img_size

    def gen_img_fs(self, mod, part_conf):
        """
        @description: make image (part type is not none) eg. ext4/vfat
        ---------
        @param:
            mod : module
            part_conf: part attribute
        -------
        @Returns: None
        -------
        """
        if part_conf['is_rootfs']:
            return

        out_img = mod["out"]
        part_name = mod["name"]

        if not is_update_image(mod, part_conf['components'], out_img):
            mod.info(f"part image {part_name} not update")
            return

        if len(part_conf['components']) != 1:
            mod.error("components error in part {}".format(part_name))
            return

        # handle ext4 part type
        file_dir = os.path.expandvars(part_conf['components'][0].split(':')[0])
        if part_conf['fs_type'] == "ext4":
            img_size = part_conf['size'] // 1024 // 1024
            if part_conf['base_name'] == "boot" or \
                    part_conf['base_name'] == "boot_r":
                cmd = [f"mkfs.ext4 -O ^has_journal -b 4096 -t ext4 {out_img} \
                       -d {file_dir} {img_size}m"]
            else:
                cmd = [f"mkfs.ext4 -b 4096 -t ext4 {out_img} \
                       -d {file_dir} {img_size}m"]
            run_shell(mod, cmd, True)
            cmd = [f"resize2fs -M {out_img}"]
            run_shell(mod, cmd, True)
        elif part_conf['fs_type'] == "fat16":
            cmd = [f"mkfs.vfat -F 16 {out_img} -C \
                {(part_conf['size'] // 1024 - 128)}"]
            run_shell(mod, cmd, True)
            cmd = [f"mcopy -s -v -i {out_img} {file_dir}* ::"]
            run_shell(mod, cmd, True)
        else:
            mod.error("current part type {} not support".format(
                part_conf['fs_type']))
            return


class package:
    def __init__(self, module="all", ignored_dep=None):
        with open(g_env["img_cmd_config"], "r") as f:
            self.cmd_conf = json.load(f)

        os.makedirs(g_env["image_out_dir"], exist_ok=True)
        os.makedirs(g_env["img_middle_dir"], exist_ok=True)
        os.makedirs(g_env["img_disk_out_dir"], exist_ok=True)
        os.makedirs(g_env["recovery_img_path"], exist_ok=True)

        with open(g_env["out_gpt_config"], "r") as f:
            self.g_conf = json.load(f)

        with open(g_env["out_gpt_recovery_config"], "r") as f:
            self.g_r_conf = json.load(f)
        self.parse_cmd()
        # for debug
        out_file = g_env["img_middle_dir"] + "/img_cmd.json"
        with open(out_file, "w") as f:
            json.dump(self.cmd_conf, f, indent=4)

        mod = module
        if mod in self.cmd_conf.keys():
            cmd_pkg = self.cmd_conf[mod]["base"]
            mod = "all"  # build all module in this cmd packages
        else:
            # for single part img build
            cmd_pkg = self.cmd_conf["part_module"]["base"]
        self.cur_cmd = self.cmd_conf[cmd_pkg]

        # all img module
        self.mod_set = {}
        # for store disk img depend list when parse img module
        self.img_part_set = {"nor": {"normal": [], "recovery": []},
                             "emmc": {"normal": [], "recovery": []}}
        self.prepare_config()

        # for build one img, and assume all its depends and files has build ok
        # if not, this will build bad img
        if mod not in self.cmd_conf.keys() and ignored_dep:
            self.mod_set[mod]["depends"] = []
            if self.mod_set[mod]["config"].get('pre_cmd', None):
                self.mod_set[mod]["config"]["pre_cmd"] = []

        # dump ota info for ota pack
        self.dump_ota_info(module)
        # dump part conf file for debug
        self.dump_config_file()
        # init img paral class object
        self.pal = pack_img(mod, self.mod_set)

    def post_cmd(self, module="all"):
        if module not in ["all", "disk"]:
            return

        for file in self.cmd_conf["post"]["rm_img_list"]:
            fl = os.path.expandvars(file)
            if os.path.isfile(fl):
                os.remove(fl)

        for file in self.cmd_conf["post"]["ota_files"]:
            if os.path.isdir(file):
                bname = os.path.basename(file.strip('/'))
                shutil.copytree(os.path.expandvars(file),
                                g_env["ota_tools_out_path"] + "/" + bname)
            else:
                shutil.copy2(os.path.expandvars(file),
                             g_env["ota_tools_out_path"] + "/")

    def dump_ota_info(self, module="all"):
        if module not in ["all", "disk"]:
            return

        # copy ota file
        if os.path.isdir(g_env["ota_tools_out_path"]):
            shutil.rmtree(g_env["ota_tools_out_path"])

        os.makedirs(g_env["ota_tools_out_path"], exist_ok=True)

        ota_info = {}
        ota_info["global"] = self.g_conf["global"]
        ota_info["nor"] = {}
        ota_info["emmc"] = {}
        for key, mod in self.mod_set.items():
            if mod["type"] not in ["img"] or \
               mod["config"]["part_type"] in ["PERMANENT"] or\
               not mod["config"]["ota_is_update"] or\
               mod["out"] in self.cmd_conf["post"]["rm_img_list"]:
                continue
            tmp = {}
            tmp["base_name"] = mod["config"]["base_name"]
            tmp["out"] = mod["out"]
            tmp["medium"] = mod["medium"]
            tmp["nose_support"] = mod["config"]["nose_support"]
            tmp["secure"] = mod["secure"]
            tmp["part_type"] = mod["config"]["part_type"]
            tmp["multi_img"] = mod["config"]["multi_img"]
            tmp["life_img"] = mod["config"]["life_img"]
            tmp["multi_key"] = mod["config"]["multi_key"]
            tmp["have_anti_ver"] = mod["config"]['have_anti_ver']
            tmp["size"] = mod["config"]["size"]
            tmp["ota_update_mode"] = mod["config"]['ota_update_mode']
            ota_info[g_env["medium_map"][mod["medium"]]][key] = tmp

        out_file = g_env["ota_tools_out_path"] + "/ota_info.json"
        with open(out_file, "w") as f:
            json.dump(ota_info, f, indent=4)

        ota_gpt = g_env["ota_tools_out_path"] + "/gpt.conf"
        del ota_info["global"]
        with open(ota_gpt, 'w') as f:
            for i, m in enumerate(ota_info.keys()):
                for part_name, part_conf in self.g_conf[m].items():
                    f.write(f"{part_name}:{part_conf['start']}:\
{part_conf['end']}:{i}\n")

    def dump_config_file(self):
        for key, mod in self.mod_set.items():
            config_file = g_env["img_middle_dir"] + mod["name"] + ".json"
            with open(config_file, "w") as f:
                json.dump(mod["config"], f, indent=4)
            # just save file path, used to make mod_set.json easy to look,
            # or it will be too big
            mod["config"] = config_file

        out_file = g_env["img_middle_dir"] + "/mod_set.json"
        with open(out_file, "w") as f:
            json.dump(self.mod_set, f, indent=4)

    def parse_mod_attr(self, config, key):
        if config[key] and config[key] in ["true", "y"]:
            config[key] = True
        else:
            config[key] = False

    def parse_img_mod(self, part, m_conf):
        part_set = []
        for ikey, img in m_conf.items():
            self.parse_mod_attr(img, "bak_diff")
            self.parse_mod_attr(img, "life_img")
            if img["keys"]:
                img["keys"] = [k for k in img["keys"] if k != ""]
            if not img["bak_diff"] and ikey.endswith(("_b", "_bak")):
                continue
            tmp = {}
            logging.info("start parse part {}".format(ikey))
            tmp["name"] = ikey
            tmp["depends"] = img["depends"]
            tmp["medium"] = img["medium"]
            tmp["path"] = "img"
            tmp["secure"] = True
            tmp["type"] = "img"
            tmp["out"] = "empty"
            tmp["post_cmd"] = part["post_cmd"]
            tmp["config"] = copy.deepcopy(img)
            tmp["config"]["multi_key"] = False
            tmp["config"]["secure"] = True
            self.mod_set[tmp["name"]] = tmp 
            part_set.append(tmp["name"])

            if ikey.endswith(("_b", "_bak")):
                base_name = ikey
            else:
                base_name = img["base_name"]

            if img["make_by_other"]:
                tmp["out"] = part["out"] + base_name + ".img"
                continue
            for key, attr in img.items():
                # make img by img module action()
                if key in ["components", "pre_cmd", "raw_img_list",
                           "post_cmd"] and attr and len(attr):
                    tmp["out"] = part["out"] + base_name + ".img"
                    break
            if tmp["out"] in ["empty"]:
                if not img["no_img"]:
                    raise BaseException("{} part should have img, but not"
                                        .format(ikey))
                continue
            comp = "components"
            if ikey.endswith(("_b", "_bak")):  # for bak diff part
                tmp["config"]["components"] = img["components_bak"]
                comp += "_bak"
            # handle nose_support with components_nose
            if img["nose_support"] and len(img["components_nose"]):
                tmp1 = copy.deepcopy(tmp)
                # unified components for pack
                tmp1["config"]["components"] = img[comp + "_nose"]
                tmp1["name"] = base_name + "_nose"
                tmp1["depends"].append(tmp["name"])
                tmp1["secure"] = False
                tmp1["config"]["secure"] = False
                tmp1["out"] = part["out"] + tmp1["name"] + ".img"
                self.mod_set[tmp1["name"]] = tmp1
                part_set.append(tmp1["name"])
            if img["keys"] and len(img["keys"]) > 1 and\
               not len(img["raw_img_list"]):
                tmp["config"]["multi_key"] = True
                for key in img["keys"][1:]:
                    tmp1 = copy.deepcopy(tmp)
                    tmp1["name"] = base_name + "_" + key
                    tmp1["config"]["keys"] = [key]
                    tmp1["out"] = part["out"] + tmp1["name"] + ".img"
                    self.mod_set[tmp1["name"]] = tmp1
                    part_set.append(tmp1["name"])
                tmp["config"]["keys"] = img["keys"][:1]  # unified key

            if img["raw_img_list"]:
                tmp["config"]["raw_img_list"] = []
                # life img alse use raw_img_list
                if not tmp["config"]["life_img"] and \
                   not tmp["config"]["multi_img"]:
                    continue
                # handle nose_support without components_nose
                if img["nose_support"] and not len(img["components_nose"]):
                    img_nose_list = []
                    for raw_img in img["raw_img_list"]:
                        if raw_img.endswith(("_a", "_b")):
                            img_tmp = raw_img[:-len("_b")]
                            img_tmp += "_nose" + raw_img[-len("_b"):]
                        else:
                            img_tmp = raw_img + "_nose"
                        img_nose_list.append(img_tmp)
                    img["raw_img_list"] += img_nose_list
                for raw_img in img["raw_img_list"]:
                    tmp1 = copy.deepcopy(tmp)
                    raw = raw_img.split(':')
                    suffix = raw[2]
                    contents = ':'.join(raw[:2])
                    if suffix.endswith("_b"):
                        part_sfx = {"BAK": "_bak",
                                    "AB": "_b"}[img["part_type"]]
                        bconfig = m_conf[img["base_name"] + part_sfx]
                        tmp1["config"]["start"] = bconfig["start"]
                        tmp1["config"]["end"] = bconfig["end"]
                    if suffix.endswith(("_a", "_b")):
                        tmp1["config"]["bak_diff"] = True
                    tmp1["config"]["components"] = [contents]
                    tmp1["name"] += "_" + suffix
                    tmp1["out"] = part["out"] + base_name +\
                        "_" + suffix + ".img"
                    if img["nose_support"] and "_nose" in tmp1["name"]:
                        tmp1["secure"] = False
                        tmp1["config"]["secure"] = False
                    part_set.append(tmp1["name"])
                    self.mod_set[tmp1["name"]] = tmp1
                    if img["keys"] and len(img["keys"]) > 1 \
                       and "_nose" not in tmp1["name"]:
                        tmp1["config"]["multi_key"] = True
                        for key in img["keys"][1:]:
                            tmp2 = copy.deepcopy(tmp1)
                            tmp2["name"] = tmp1["name"] + "_" + key
                            tmp2["config"]["keys"] = [key]
                            tmp2["out"] = tmp1["out"][:-len(".img")] + \
                                "_" + key + ".img"
                            part_set.append(tmp2["name"])
                            self.mod_set[tmp2["name"]] = tmp2
                        tmp1["config"]["keys"] = img["keys"][:1]  # unified key
                if len(tmp["config"]["components"]) == 0:
                    tmp["config"]["components"] = tmp1["config"]["components"]
        return part_set

    def parse_mod(self, clas, conf):
        for mkey, medium in conf.items():  # nor emmc or ufs
            if mkey in ["type"]:
                continue
            for pkey, part in medium.items():  # normal or recovery
                if pkey in ["type"]:
                    continue
                if part["status"] != "y":
                    continue
                if pkey in ["normal"]:
                    m_conf = self.g_conf[g_env["medium_map"][mkey]]
                else:
                    m_conf = self.g_r_conf[g_env["medium_map"][mkey]]
                if clas in ["img"]:
                    self.img_part_set[g_env["medium_map"][mkey]][pkey] = \
                            self.parse_img_mod(part, m_conf)
                    continue
                mod_name = clas + "_" + mkey + "_" + pkey
                tmp = {}
                tmp["name"] = mod_name
                # nor disk depends on  img, same as emmc
                tmp["depends"] = self.img_part_set[
                                 g_env["medium_map"][mkey]][pkey]
                tmp["medium"] = mkey
                tmp["post_cmd"] = part["post_cmd"]
                tmp["path"] = "img"
                tmp["secure"] = True
                tmp["type"] = clas
                if "boot" in part.keys():
                    tmp["boot"] = part["boot"]
                tmp["out"] = part["out"]
                tmp["config"] = m_conf
                self.mod_set[mod_name] = tmp
            medium_imgs = self.img_part_set[g_env["medium_map"][mkey]]
            for key in medium_imgs["recovery"]:
                old_depends = self.mod_set[key]["depends"]
                new_depends = medium_imgs["normal"]
                self.mod_set[key]["depends"] = \
                    list(set(old_depends + new_depends))

    # only for mcu raw_img_list
    def parse_mul_disk(self, base_mod, suffix=""):
        raw_img_list = None
        diff_key = None
        diff_img = None
        for key, img in base_mod["config"].items():
            if not img["multi_img"]:
                continue
            if img["raw_img_list"] and not raw_img_list:
                raw_img_list = img["raw_img_list"]
                diff_key = key
                diff_img = img
                break

        if not diff_key:
            return
        suffix += ".img"
        for raw_img in raw_img_list:
            if diff_img["nose_support"]:
                if base_mod["secure"] and "_nose" in raw_img:
                    continue
                if not base_mod["secure"] and "_nose" not in raw_img:
                    continue
            raw = raw_img.split(':')
            suffix1 = raw[2]
            if suffix1.endswith("_b"):
                a_mod = diff_key + "_" + suffix1[:-len("_b")] + "_a"
                if a_mod not in self.mod_set.keys():
                    raise BaseException("ab diff img not have a img mod")
                continue
            mod = copy.deepcopy(base_mod)
            mod["name"] += "_" + suffix1
            mod["base"] = base_mod["out"]
            mod["base_diff"] = [diff_key + "_" + suffix1]
            sc_key = "static_config_" + suffix1
            if sc_key in self.mod_set:
                mod["base_diff"].append(sc_key)             
            if suffix1.endswith("_a"):
                b_mod = diff_key + "_" + suffix1[:-len("_a")] + "_b"
                if b_mod not in self.mod_set.keys():
                    raise BaseException("ab diff img not have b img mod")

                mod["base_diff"].append(b_mod)
            mod["out"] = mod["out"][:-len(suffix)]
            mod["out"] += "_" + suffix1.replace("_nose", "") + suffix
            mod["depends"] = [base_mod["name"]]
            self.mod_set[mod["name"]] = mod

    def parse_disk(self):
        for name in list(self.mod_set.keys()):
            mod = self.mod_set[name]
            if mod["type"] != "disk":
                continue

            boot_mod = mod["boot"]
            if mod["medium"] in ["emmc", "ufs"]:
                boot_mod += name[len("disk"):]
                mod["boot"] = self.mod_set[boot_mod]["boot"]
                mod["depends"].append(boot_mod)
            elif mod["medium"] in ["nor"]:
                mod["boot"] = self.mod_set[boot_mod]["out"]
                self.parse_mul_disk(mod, "")
                # parse for nose flash disk mod
                boot_mod += "_nose"
                if boot_mod in self.mod_set.keys():
                    mod1 = copy.deepcopy(mod)
                    mod1["out"] = mod1["out"][:-len(".img")] + "_nonsec.img"
                    mod1["base"] = mod["out"]
                    mod1["depends"] = [mod["name"]]
                    mod1["base_diff"] = []
                    for key, img in mod["config"].items():
                        # handle nose_support with components_nose
                        if img["nose_support"] and len(img["components_nose"]):
                            nose_key = img["base_name"] + "_nose"
                            if nose_key in list(self.mod_set.keys()) and\
                               nose_key not in mod1["base_diff"]:
                                mod1["base_diff"].append(nose_key)

                    mod1["name"] += "_nose"
                    mod1["secure"] = False
                    mod1["boot"] = mod1["boot"][:-len(".img")] + "_nose.img"
                    self.mod_set[mod1["name"]] = mod1
                    self.parse_mul_disk(mod1, "_nonsec")
        return 

    def prepare_config(self):
        for key, attr in self.cur_cmd.items():
            if key in ["type", "base"]:
                continue
            if key in ["gpt", "img", "disk"]:
                self.parse_mod(key, attr)
            elif key in ["ota"]:
                logging.info("ota config")

        self.parse_disk()

    def parse_cmd(self):
        self.parse_link("", self.cmd_conf)
        self.parse_env(self.cmd_conf)

    def parse_link_path(self, parent, link, val=None):
        path = link.split(".")
        if path[0] == "":
            top_link = self.cmd_conf
            path = path[1:]
        else:
            top_link = parent
        ta = top_link
        for spath in path[:-1]:
            ta = ta[spath]

        if val is not None:
            ta[path[-1]] = val
        return ta[path[-1]]

    def parse_link(self, cur_key, parent):
        if cur_key == "":
            conf = parent
        else:
            conf = parent[cur_key]

        if not isinstance(conf, dict):
            return

        for key, attr in conf.items():
            if isinstance(attr, dict):
                self.parse_link(key, conf)
    
        if "type" not in list(conf.keys()):
            return
        if conf["type"] == "link":
            ta = self.parse_link_path(parent, conf["link"])
            parent[cur_key] = copy.deepcopy(ta)
            if "link_diff" not in list(conf.keys()):
                return

            for key, attr in conf["link_diff"].items():
                self.parse_link_path(parent, key, attr)

    def _parse_attr_env(self, attr):
        out_attr = None
        if isinstance(attr, list):
            bin_list = []
            for bin1 in attr:
                bin_list.append(os.path.expandvars(bin1))
            out_attr = bin_list
        else:
            out_attr = os.path.expandvars(attr)

        return out_attr

    def parse_env(self, conf):
        if not isinstance(conf, dict):
            return

        for key, attr in conf.items():
            if key in ["type", "base"]:
                continue
            if isinstance(attr, list):
                l_tmp = []
                for l1 in attr:
                    l_tmp.append(os.path.expandvars(l1))
                conf[key] = l_tmp
                continue
            if attr["type"] == "image":
                attr["status"] = self._parse_attr_env(attr["status"])
                attr["out"] = self._parse_attr_env(attr["out"])
                if "boot" in attr.keys():
                    attr["boot"] = self._parse_attr_env(attr["boot"])
                continue

            if isinstance(attr, dict):
                self.parse_env(attr)

    def __call__(self, module="all", operate="build"):
        self.pal(operate)
        # do post
        self.post_cmd(module)


def main(argv):
    module = "all"
    ignored_depends = None
    try:
        opts, args = getopt.getopt(argv[1:], "him:", ["help"])
    except getopt.GetoptError:
        usage()
        sys.exit(2)

    for opt, arg in opts:
        if opt in ("-h", "--help"):
            usage()
            sys.exit()
        elif opt == "-m":
            module = arg
        elif opt == "-i":
            ignored_depends = "y"
        else:
            usage()
            sys.exit()
    try:
        pkg = package(module, ignored_depends)
        pkg(module)
    except (BaseException, Exception) as e:
        logging.error(e)
        logging.error(e.__traceback__.tb_frame.f_globals["__file__"])
        logging.error(e.__traceback__.tb_lineno)
        traceback.print_exc()
        if os.path.isfile(os.getenv('OUTPUT_LOG_DIR') +
                          "/package.log"):
            with open(os.getenv('OUTPUT_LOG_DIR') + "/package.log",
                      'r') as f:
                print(f.read())
        sys.exit(-1)


if __name__ == '__main__':
    os.makedirs(os.getenv('OUTPUT_LOG_DIR'), exist_ok=True)
    logging.basicConfig(level=logging.INFO,
                        filename=os.getenv('OUTPUT_LOG_DIR') + "/package.log",
                        filemode="w",
                        format="%(asctime)s - %(filename)s - %(funcName)s \
                                - %(levelname)s - %(message)s"
                        .replace('    ', ''))
    main(sys.argv)
