#!/usr/bin/env python3
import getopt
import os
import re
import sys
import json
import logging
from core_utils import trans_unit
from parse_env import env_setup


def usage():
    print("Usage: GPTParse.py -s <parameters>")
    print("GPTParse.py -s <part_name:attribute>")
    print("part_name=uboot, boot, system, all ... etc.")
    print("attribute=start, end, size, all etc.")
    print("(e.g.) print the size of uboot, run \"GPTParse.py -s uboot:size\"")

g_env = env_setup()


class Partition():
    def __init__(self, part_name, part_conf, part_num, cur_start) -> None:
        self.part_name = part_name
        with open(g_env["gpt_sub_tmp_file"]) as f:
            self.conf = json.load(f)
        self.conf['part_num'] = part_num
        self.conf['start'] = cur_start
        try:
            self._parse(part_conf)
        except BaseException as e:
            raise BaseException("{} -> parse part {} failed"
                                .format(e, part_name))

    def __getitem__(self, key):
        return self.conf[key]

    def __setitem__(self, key, val):
        self.conf[key] = val

    def get_conf(self):
        return self.conf

    def _parse_components(self, components_name, components):
        image_sum = 0
        for image in components:
            image_size = image.split(':')[1]
            image_size = trans_unit(image_size, 'b', g_env["blk_sz"])
            image = image.split(':')[0] + ":" + str(image_size)
            image_sum += image_size
            self.conf[components_name].append(image)
        return image_sum

    def _parse_raw_img_list(self, raw_img_list_name, raw_img_list):
        if isinstance(raw_img_list, str):
            with open(os.path.expandvars(raw_img_list), "r") as f:
                raw_img_list = json.load(f)

        for raw_img in raw_img_list:
            parts = raw_img.split(':')
            raw_img_suffix = parts[2] if len(parts) > 2 else ""
            raw_img_size = raw_img.split(':')[1]
            raw_img_size = \
                trans_unit(raw_img_size, 'b', g_env["blk_sz"])
            raw_img = raw_img.split(':')[0] + ":" + str(raw_img_size) \
                + ":" + raw_img_suffix
            self.conf[raw_img_list_name].append(raw_img)

    def _parse(self, part_conf):
        if part_conf.get('size', None):
            self.conf['end'], self.conf['size'] = sz_to_start_end(
                self.conf['start'], part_conf['size'])
        else:
            logging.error("part {} config without size"
                .format(self.part_name))
            sys.exit(1)

        env_prog = re.compile(r'\${(\w+)}')
        env_fun = lambda mh: os.getenv(mh.group(1), "")
        for key, attr in self.conf.items():
            if key in ['start', 'end', 'size', 'part_num']:
                continue

            part_attr = part_conf.get(key, None)
            if part_attr in [False, None]:
                continue

            image_sum = 0

            if isinstance(part_attr, str) and key not in ['raw_img_list']:
                self.conf[key] = re.sub(env_prog, env_fun, part_attr)
                continue
            if key in ['components', 'components_nose',
                       'components_bak', 'components_bak_nose']:
                image_sum = self._parse_components(key, part_attr)
                if image_sum > self.conf['size']:
                    logging.error(
                        "Image size exceeds partition limit in {} {} {}"
                        .format(self.part_name, type(image_sum),
                                type(self.conf['size'])))
                    sys.exit(1)
            elif key in ['raw_img_list']:
                self._parse_raw_img_list(key, part_attr)
            elif key in ['depends']:
                for dep in part_attr:
                    self.conf[key].append(dep)
            elif isinstance(part_attr, list):
                tmp_list = []
                for ll in part_attr:
                    tmp_list.append(re.sub(env_prog, env_fun, ll))
                self.conf[key] = tmp_list
            else:
                self.conf[key] = part_attr

def convertJSON(partition_list) -> list:
    partitions_json = {}
    for partition in partition_list:

        partitions_json[partition.part_name] = partition.get_conf()

    return partitions_json


def get_sys_ver() -> str:
    ver_file = g_env["deploy_rootfs_dir"] + "/etc/version"
    if not os.path.isfile(ver_file):
        return ""
    ver = None
    with open(ver_file, 'r') as f:
        ver = f.readline()
    return ver.strip()


class Partition_Table():
    def __init__(self) -> None:
        self.nor_part_num = 1
        self.emmc_part_num = 1
        self.nor_cur_start = 0
        self.emmc_cur_start = g_env["erase_size"]["emmc"]
        self.nor_align = g_env["erase_size"]["nor"]
        self.emmc_align = g_env["erase_size"]["emmc"]
        self.nor_partitions_list = []
        self.emmc_partitions_list = []
        self.part_global = None
        # self.backup_slot_count = None
        self.AB_part_a = None
        self.AB_part_b = None
        self.BAK_part_bak = None
        self.backup_dir = None

    def append_global_config(self, global_conf):
        global_conf['sys_version'] = get_sys_ver()
        self.part_global = global_conf
        # self.backup_slot_count = self.part_global['backup_slot_count']
        self.AB_part_a = self.part_global['AB_part_a']
        self.AB_part_b = self.part_global['AB_part_b']
        self.BAK_part_bak = self.part_global['BAK_part_bak']
        self.backup_dir = self.part_global['backup_dir']

    def _append_part(self, part_name, part_conf) -> None:
        if part_conf.get("medium", None) and part_conf['medium'] == "emmc":
            self._append_emmc(part_name, part_conf)
        elif part_conf.get("medium", None) and part_conf['medium'] == "nor":
            self._append_nor(part_name, part_conf)
        else:
            logging.error("{} is not supported on partition {}".format(
                part_conf['medium'], part_name))
            sys.exit(1)

    def append_part(self, part_name, part_conf) -> None:
        part_conf['base_name'] = part_name
        if part_conf.get("part_type", None) and part_conf['part_type'] == "AB":
            part_name_A = part_name + self.AB_part_a
            self._append_part(part_name_A, part_conf)
            part_name_B = part_name + self.AB_part_b
            self._append_part(part_name_B, part_conf)
        elif (part_conf.get("part_type", None) and
              part_conf['part_type'] == "BAK"):
            self._append_part(part_name, part_conf)
            bak_part_name = part_name + self.BAK_part_bak
            self._append_part(bak_part_name, part_conf)

            # TODO There is currently only one bak partition,
            # remove the bak partition count

            # for i in range(1, self.backup_slot_count):
            #     bak_part_name = part_name + self.BAK_part_bak + str(i)
            #     self._append_part(bak_part_name, part_conf)
        else:
            self._append_part(part_name, part_conf)

    def _append_nor(self, part_name, part_conf):
        self.nor_partitions_list.append(
            Partition(part_name, part_conf, self.nor_part_num,
                      self.nor_cur_start))
        part_size = self.nor_partitions_list[-1]['size']
        if (part_size % self.nor_align != 0):
            logging.error(f"NOR partitions must be {self.nor_align // 1024}k \
                aligned, current {part_name} partition size is {part_size}"
                          .replace('  ', ''))
            sys.exit(1)
        self.nor_part_num += 1
        self.nor_cur_start += part_size

    def _append_emmc(self, part_name, part_conf):
        self.emmc_partitions_list.append(
            Partition(part_name, part_conf, self.emmc_part_num,
                      self.emmc_cur_start))
        part_size = self.emmc_partitions_list[-1]['size']
        if (part_size % self.emmc_align != 0):
            logging.error(f"EMMC partitions must be {self.emmc_align // 1024}k\
                 aligned, current {part_name} partition size is {part_size}"
                          .replace('  ', ''))
            sys.exit(1)
        self.emmc_part_num += 1
        self.emmc_cur_start += part_size


def sz_to_start_end(start, _size) -> int:
    """
    @description: calculator 'start' and 'end', uint is sector
    ---------
    @param:
        prev_end: End of the previous partition
        __size: Size of the current partition With unit
    -------
    @Returns: the start end size of the current partition
    -------
    """
    size = trans_unit(_size, 'b', g_env["blk_sz"])
    end = start + size - 1

    return end, size


def _parse(_conf_d, gpt_path, gpt_out_file=g_env["out_gpt_config"]) -> dict:
    """
    @description: Parse partition config JSON file,
        add 'start'/'end'/'size'/'part_type'/'mounttype'.
        Then it is saved as json in the out directory.
    ---------
    @param: JSON data obtained from partition JSON
    -------
    @Returns: Parsed JSON data
    -------
    """
    parttion_table = Partition_Table()
    conf_d = {}
    for key, attr in _conf_d.items():
        if key == "global":
            parttion_table.append_global_config(attr)
            continue
        part_name = key
        if "PA_" in key or "PB_" in key:
            key = key[3:]
        # Resolve sub_config path: use PARTITION_SUB_CONFIG_DIR override when set
        # (set by partitions_kms_wrapper.py to sub_config_kms/ for KMS builds).
        # Falls back to the default sub_config/ if the KMS file is missing,
        # has invalid JSON, or doesn't contain the required attribute key.
        _default_conf = gpt_path + "/sub_config/" + key + ".json"
        _kms_dir = os.getenv('PARTITION_SUB_CONFIG_DIR')
        _kms_file = os.path.join(_kms_dir, key + ".json") if _kms_dir else None
        part_config_file = _kms_file if (_kms_file and os.path.isfile(_kms_file)) else _default_conf
        try:
            with open(part_config_file, "r") as f:
                part_all_conf = json.load(f)
            if not part_all_conf.get(attr, None):
                raise OSError("config {} not in {}".format(
                    attr, part_config_file))
            parttion_table.append_part(part_name, part_all_conf[attr])
        except (OSError, ValueError) as e:
            if part_config_file != _default_conf:
                logging.warning("[KMS] sub_config override {} failed ({}), "
                                "falling back to default {}".format(
                                    part_config_file, e, _default_conf))
                try:
                    with open(_default_conf, "r") as f:
                        part_all_conf = json.load(f)
                    if not part_all_conf.get(attr, None):
                        raise OSError("config {} not in {}".format(
                            attr, _default_conf))
                    parttion_table.append_part(part_name, part_all_conf[attr])
                except (OSError, ValueError) as e2:
                    logging.error(e2)
            else:
                logging.error(e)
    # print(nor_partitions.partitions_list)
    conf_d["global"] = parttion_table.part_global
    conf_d["nor"] = convertJSON(parttion_table.nor_partitions_list)
    conf_d["emmc"] = convertJSON(parttion_table.emmc_partitions_list)
    json_data = json.dumps(conf_d, indent=4, separators=(',', ': '))
    if not os.path.exists(os.path.dirname(gpt_out_file)):
        os.makedirs(os.path.dirname(gpt_out_file))
    with open(gpt_out_file, 'w') as f:
        f.write(json_data)
    return conf_d




def parse_conf(config_path, gpt_out_file=g_env["out_gpt_config"]) -> dict:
    """
    @description: Determine which of the parsed JSON and
        the original JSON is updated, and return the latest JSON data
    ---------
    @param: partition table path
    -------
    @Returns: Parsed JSON data
    -------
    """
    with open(config_path, 'r') as ff:
        conf_d = json.load(ff)
    return _parse(conf_d, os.path.dirname(config_path), gpt_out_file)


def search_part(part, attribute) -> any:
    """
    @description: search partition attribute
    ---------
    @param:
        part: partition name,
        attribute: partition attribute
    -------
    @Returns: partition attribute value
    -------
    """
    if not part.endswith('_r'):
        with open(g_env["out_gpt_config"], "r") as f:
            conf_d = json.load(f)
    else:
        with open(g_env["out_gpt_recovery_config"], "r") as f:
            conf_d = json.load(f)
    part_a = f"{part}{conf_d['global']['AB_part_a']}"
    if conf_d.get("nor", None) and (part in conf_d['nor'] or
                                    part_a in conf_d['nor']):
        if part_a in conf_d['nor']:
            part_conf = conf_d['nor'][part_a]
        else:
            part_conf = conf_d['nor'][part]
        result = part_conf[attribute]
    elif conf_d.get("emmc", None) and (part in conf_d['emmc'] or
                                       part_a in conf_d['emmc']):
        if part_a in conf_d['emmc']:
            part_conf = conf_d['emmc'][part_a]
        else:
            part_conf = conf_d['emmc'][part]
        result = part_conf[attribute]
    else:
        logging.error(part, "not in ", g_env["gpt_config"])
        sys.exit()
    if attribute == "components" or attribute == "components_nose":
        for res in result:
            print(res.split(':')[0])
    else:
        print(result)
    return result


def get_mtd_patrs():
    with open(g_env["out_gpt_config"], "r") as f:
        conf_d = json.load(f)
    nor_conf = conf_d['nor']
    mtd_ids = "nor0"
    mtd_patrs = "mtdparts=" + mtd_ids + ":"
    for part_name, part_conf in nor_conf.items():
        part_size = trans_unit(str(part_conf['size']), "m", g_env["blk_sz"])
        if (part_size != 0):
            part_size = str(part_size) + "m"
        else:
            part_size = trans_unit(str(part_conf['size']),
                                   "k",
                                   g_env["blk_sz"])
            part_size = str(part_size) + "k"
        mtd_patrs += f"{part_size}@{hex(part_conf['start'])}({part_name}),"
    mtd_patrs += "-(others)"
    print(mtd_patrs)


def main(argv):
    try:
        opts, args = getopt.getopt(argv[1:], "hs:pm", ["help"])
    except getopt.GetoptError:
        usage()
        sys.exit(1)
    for opt, arg in opts:
        if opt in ("-h", "--help"):
            usage()
            sys.exit(0)
        elif opt == "-s":
            arg = arg.split(':')
            if len(arg) != 2:
                usage()
                sys.exit(1)
            search_part(arg[0], arg[1])
        elif opt == "-p":
            parse_conf(g_env["gpt_config"], g_env["out_gpt_config"])
            parse_conf(g_env["gpt_recovery_config"],
                       g_env["out_gpt_recovery_config"])
        elif opt == "-m":
            get_mtd_patrs()
        else:
            usage()
            sys.exit(1)


if __name__ == '__main__':
    logging.basicConfig(format='{}:%(levelname)s:%(message)s'.format(
        sys.argv[0]), level='ERROR')
    main(sys.argv)
