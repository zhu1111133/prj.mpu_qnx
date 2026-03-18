#!/usr/bin/env python3
import json
import re
import sys
import getopt
import os
import copy
import struct
import binascii
import logging

# KMS integration note:
# FPT encryption is handled by partitions.py / pack_flash_img.py
# which will use KMS when PART_BUILD_WITH_KMS_KEYS=y
# This script generates the FPT structure; encryption happens downstream


def trans_size(str):
    if str.isdigit():
        return int(str)
    if not str[:-1].isdigit():
        logging.error("Error: unknow size -> {}".format(str))
        sys.exit()

    size = int(str[:-1])
    if str.endswith("b"):
        return size
    elif str.endswith("k"):
        return size * 1024
    elif str.endswith("m"):
        return size * 1024 * 1024
    elif str.endswith("g"):
        return size * 1024 * 1024 * 1024
    else:
        logging.error("Error: unknow size -> {}".format(str))
        sys.exit()


class env_setup():
    def __init__(self):
        gpt = os.getenv("GPT_CONFIG")
        if not gpt:
            logging.error("Error: not find gpt: please source env first")
            sys.exit()
        gpt = os.getenv("PRODUCT_IMAGE_DIR") + "/" + \
            os.path.basename(gpt)
        with open(gpt, "r") as f:
            self.gpt_cfg = json.load(f)
        gpt_recovery = os.getenv("GPT_RECOVERY_CONFIG")
        gpt_recovery = os.getenv("PRODUCT_IMAGE_DIR") + "/" + \
            os.path.basename(gpt_recovery)
        with open(gpt_recovery, "r") as f:
            self.gpt_recovery_cfg = json.load(f)


g_env = env_setup()


class miscCfg():
    def __init__(self, config_file):
        self.del_list = ["comment"]
        self.out_cfg_file = os.getenv("TARGET_DEPLOY_DIR") + "/fpt/" +\
            os.path.basename(config_file)

        # top level config must be img type
        with open(config_file) as f:
            self.conf = json.load(f)

        self.parse()
        with open(self.out_cfg_file, "w") as f:
            json.dump(self.conf, f, indent=4)

        self.parse_env(self.conf)
        self.update_img_size()

    def update_img_size(self):
        imgsize = 0
        for key, attr in self.conf["img"].items():
            imgsize += attr["size"]
        imgsize += 16  # Tag
        ivt_body = self.conf["img"]["ivt_host"]["img"]["ivt_body"]
        ivt_body["img"]["fpt_size"]["val"] = imgsize
        ivt_body_b = self.conf["img"]["ivt_host_b"]["img"]["ivt_body"]
        ivt_body_b["img"]["fpt_size"]["val"] = imgsize
        ivt_body_r = self.conf["img"]["ivt_host_r"]["img"]["ivt_body"]
        ivt_body_r["img"]["fpt_size"]["val"] = imgsize

    def parse_env(self, conf):
        if not isinstance(conf, dict):
            return
        prog = re.compile(r'\${(\w+)}')
        fun = lambda mh: os.getenv(mh.group(1), "")
        for key, attr in conf.items():
            if isinstance(attr, dict):
                self.parse_env(attr)
            if isinstance(attr, str):
                conf[key] = re.sub(prog, fun, attr)

    def parse(self):
        self.del_comment(self.conf)
        self.parse_size(self.conf)
        self.parse_link("", self.conf)
        self.parse_value(self.conf, "")
        self.parse_format(self.conf)

    def parse_format(self, conf):
        if not isinstance(conf, dict):
            return
        if conf["type"] not in ["img", "array"]:
            return

        fmt = "<"
        if conf["type"] == "img":
            for key, attr in conf[conf["type"]].items():
                if attr["type"] in ["int", "crc32"]:
                    if attr["size"] == 1:
                        fmt += "B"
                    elif attr["size"] == 2:
                        fmt += "H"
                    elif attr["size"] == 4:
                        fmt += "I"
                    elif attr["size"] == 8:
                        fmt += "Q"
                    else:
                        fmt += "{}s".format(attr["size"])
                else:
                    fmt += "{}s".format(attr["size"])
                if isinstance(attr, dict):
                    self.parse_format(attr)
            if conf["format"] == "":
                conf["format"] = fmt

        if conf["type"] == "array":
            fmt = conf["format"] * len(conf["array"].keys())
            conf["format"] = fmt

    def parse_value(self, conf, suffix):
        cur_suffix = suffix
        if "suffix" in list(conf.keys()):
            cur_suffix = conf["suffix"]

        for key, attr in conf.items():
            if isinstance(attr, dict):
                self.parse_value(attr, cur_suffix)
                continue

            if not isinstance(attr, str):
                continue
            if "{suffix}" in attr:
                conf[key] = attr.replace("{suffix}", cur_suffix)
            if key == "part_offset":
                if "{suffix}" in conf["part_name"]:
                    part_name = conf["part_name"].replace(
                                "{suffix}", cur_suffix)
                else:
                    part_name = conf["part_name"]
                logging.info("suffix: {} part_name {}".format(cur_suffix,
                                                              part_name))
                if cur_suffix == "_r":
                    r_part = g_env.gpt_recovery_cfg["nor"][part_name]
                    conf[key] = g_env.gpt_cfg["nor"]["recovery"]["start"] + \
                        r_part["start"]
                else:
                    conf[key] = g_env.gpt_cfg["nor"][part_name]["start"]

    def parse_link(self, cur_key, parent):
        if cur_key == "":
            conf = parent
        else:
            conf = parent[cur_key]
        if not isinstance(conf, dict):
            return

        if conf["type"] == "img":
            for key in list(conf["img"].keys()):
                self.parse_link(key, conf["img"])
            return
 
        if conf["type"] != "link":
            return

        link = copy.deepcopy(parent[conf["link"]])
        parent[cur_key] = link
        if "link_diff" not in list(conf.keys()):
            return

        for key, attr in conf["link_diff"].items():
            path = key.split(".")
            ta = link
            for spath in path[:-1]:
                ta = ta[spath]
            ta[path[-1]] = attr
            self.parse_link(path[-1], ta)

    def parse_size(self, conf):
        if not isinstance(conf, dict):
            return
        for key, attr in conf.items():
            if isinstance(attr, dict):
                self.parse_size(attr)

        if "size" in conf.keys():
            conf["size"] = trans_size(conf["size"])

    def del_comment(self, conf):
        for key in list(conf.keys()):
            if key in self.del_list:
                del conf[key]
                continue
            if isinstance(conf[key], dict):
                self.del_comment(conf[key])


class gen_misc():
    def __init__(self, config_file):
        self.cfg = miscCfg(config_file)
        self.out_img = os.getenv("TARGET_DEPLOY_DIR") + "/fpt/" + \
            os.path.splitext(os.path.basename(config_file))[0] + \
            ".bin"

    def __call__(self):
        self.make_misc_img(self.cfg.conf)

    def make_misc_img(self, conf):
        if not isinstance(conf, dict):
            return None
        if conf["type"] not in ["img", "array"]:
            return None

        with open(self.out_img, "wb") as f:
            f.write(self.make_img_data(self.cfg.conf))
        print("output: {}".format(self.out_img))
     
    def make_img_data(self, conf):
        if conf["type"] not in ["img"]:
            return
        img_list = []
        for key, attr in conf["img"].items():
            if attr["type"] == "file":
                with open(attr["val"], "rb") as f:
                    img_list.append(f.read())
            if attr["type"] in ["int"]:
                if attr["size"] in [1, 2, 4, 8]:
                    img_list.append(attr["val"])
                else:
                    img_list.append(attr["val"].to_bytes(1,
                                    byteorder='little') * attr["size"])

            if attr["type"] in ["crc32"]:
                img_list.append(binascii.crc32(img_list[-1]) & 0xFFFFFFFF)
            if attr["type"] == "str":
                img_list.append("{:<{}}".format(attr["val"],
                                                attr["size"]).encode('utf-8'))
            if attr["type"] == "img":
                img_list.append(self.make_img_data(attr))
            if attr["type"] == "array":
                img_list.append(self.make_array_data(attr))

        return struct.pack(conf["format"], *img_list)

    def make_array_data(self, conf):
        if conf["type"] not in ["array"]:
            return

        data_list = []
        for key, attr in conf["array"].items():
            for val in attr.values():
                if isinstance(val, str):
                    if val == "0":
                        data = int(val).to_bytes(1, byteorder='little')
                        data_list.append(data)
                    else:
                        data_list.append(val.encode('utf-8'))
                else:
                    data_list.append(val)

        return struct.pack(conf["format"], *data_list)


def usage():
    print("python3 gen_fpt.py -f misc.json")


def main(argv):
    if len(argv) == 1:
        usage()
        sys.exit(1)

    try:
        opts, args = getopt.getopt(argv[1:], "hf:", ["help"])
    except getopt.GetoptError:
        usage()
        sys.exit(1)
    for opt, arg in opts:
        if opt in ("-h", "--help"):
            usage()
            sys.exit(0)
        elif opt == "-f":
            misc = gen_misc(arg)
            misc()
        else:
            usage()
            sys.exit(1)


if __name__ == '__main__':
    logging.basicConfig(level=logging.INFO,
                        filename=os.getenv('OUTPUT_LOG_DIR') +
                        "/fpt.log",
                        filemode="w",
                        format="%(asctime)s - %(filename)s - %(funcName)s \
- %(levelname)s - %(message)s")
    
    main(sys.argv)
