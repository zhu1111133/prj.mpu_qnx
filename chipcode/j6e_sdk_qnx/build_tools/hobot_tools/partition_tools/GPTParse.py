#!/usr/bin/env python3
import getopt
import os
import re
import sys
import json
import logging
from core_utils import trans_unit


def usage():
    print("Usage: GPTParse.py -s <parameters>")
    print("GPTParse.py -s <part_name:attribute>")
    print("part_name=uboot, boot, system, all ... etc.")
    print("attribute=start, end, size, all etc.")
    print("(e.g.) print the size of uboot, run \"GPTParse.py -s uboot:size\"")


class env_setup:
    """
    @description: export envrionment var
    ---------
    @param: None
    -------
    @Returns: None
    -------
    """

    def __init__(self) -> None:
        self.blk_sz = int(os.getenv('BLK_SZ'))
        self.mmc_ufs_erase_size = int(os.getenv('MMC_UFS_ERASE_SIZE'))
        self.nor_erase_size = int(os.getenv('NOR_ERASE_SIZE'))
        self.hyper_erase_size = int(os.getenv('HYPER_ERASE_SIZE'))
        self.rootfs_dir = os.getenv('DEPLOY_ROOTFS_DIR')
        self.gpt_config = os.getenv('GPT_CONFIG')
        self.etc_file = os.getenv('HR_TOP_DIR') + "/prebuilt/etc/version"
        self.out_gpt_config = os.getenv(
            'PRODUCT_IMAGE_DIR') + "/" + os.path.basename(self.gpt_config)
        self.gpt_recovery_config = os.getenv('GPT_RECOVERY_CONFIG')
        self.out_gpt_recovery_config = (os.getenv(
            'PRODUCT_IMAGE_DIR') + "/" +
            os.path.basename(self.gpt_recovery_config))

g_env = env_setup()


class Partition():
    def __init__(self, part_name, part_conf, part_num, cur_start) -> None:
        self.base_name = None
        self.part_name = part_name
        self.part_num = part_num
        self.components = []
        self.components_nose = []
        self.raw_img_list = []
        self.ota_more_image = []
        self.depends = []
        self.is_rootfs = False
        self.fstype = None
        self.nose_support = None
        self.part_type = None
        self.part_type_guid = None
        self.pre_cmd = None
        self.post_cmd = None
        self.size = None
        self.start = cur_start
        self.end = None
        self.ota_update_mode = None
        self.ota_is_update = None
        self.medium = None
        self.magic = None
        self.have_anti_ver = None
        self.load_addr = None
        self.entry_addr = None
        self.encrypt_type = None
        self._parse(part_conf)

    def _parse(self, part_conf):
        image_sum = 0
        image_nose_sum = 0
        if part_conf.get('components', None):
            for image in part_conf['components']:
                image_size = image.split(':')[1]
                image_size = trans_unit(image_size, 'b', g_env.blk_sz)
                image = image.split(':')[0] + ":" + str(image_size)
                image_sum += image_size
                self.components.append(image)
        if part_conf.get('components_nose', None):
            for image in part_conf['components_nose']:
                image_nose_size = image.split(':')[1]
                image_nose_size = \
                    trans_unit(image_nose_size, 'b', g_env.blk_sz)
                image = image.split(':')[0] + ":" + str(image_nose_size)
                image_nose_sum += image_nose_size
                self.components_nose.append(image)
        if part_conf.get('raw_img_list', None):
            for raw_img in part_conf['raw_img_list']:
                parts = raw_img.split(':')
                raw_img_suffix = parts[2] if len(parts) > 2 else ""
                raw_img_size = raw_img.split(':')[1]
                raw_img_size = \
                    trans_unit(raw_img_size, 'b', g_env.blk_sz)
                raw_img = raw_img.split(':')[0] + ":" + str(raw_img_size) \
                    + ":" + raw_img_suffix
                self.raw_img_list.append(raw_img)
        if part_conf.get('depends', None):
            self.depends = part_conf['depends']
        if part_conf.get('base_name', None):
            self.base_name = part_conf['base_name']
        if part_conf.get('pre_cmd', None):
            self.pre_cmd = part_conf['pre_cmd']
        if part_conf.get('post_cmd', None):
            self.post_cmd = part_conf['post_cmd']
        if part_conf.get('fs_type', None):
            self.fstype = part_conf['fs_type']
        if part_conf.get('nose_support', None):
            self.nose_support = part_conf['nose_support']
        if part_conf.get('is_rootfs', None):
            self.is_rootfs = part_conf['is_rootfs']
        if part_conf.get('medium', None):
            self.medium = part_conf['medium']
        if part_conf.get('ota_is_update', None):
            self.ota_is_update = part_conf['ota_is_update']
        if part_conf.get('ota_update_mode', None):
            self.ota_update_mode = part_conf['ota_update_mode']
        if part_conf.get('part_type', None):
            self.part_type = part_conf['part_type']
        if part_conf.get('part_type_guid', None):
            self.part_type_guid = part_conf['part_type_guid']
        if part_conf.get('size', None):
            self.end, self.size = sz_to_start_end(
                self.start, part_conf['size'])
        if part_conf.get('magic', None):
            self.magic = part_conf['magic']
        if part_conf.get('have_anti_ver', None):
            self.have_anti_ver = part_conf['have_anti_ver']
        if part_conf.get('load_addr', None):
            self.load_addr = part_conf['load_addr']
        if part_conf.get('entry_addr', None):
            self.entry_addr = part_conf['entry_addr']
        if part_conf.get('encrypt_type', None):
            prog = re.compile(r'\${(\w+)}')
            encrypt_type_str = prog.match(part_conf['encrypt_type'])
            self.encrypt_type = os.getenv(encrypt_type_str.group(1))
        if part_conf.get('ota_more_image', None):
            for ota_img in part_conf['ota_more_image']:
                self.ota_more_image.append(ota_img)
        if image_sum > self.size:
            logging.error(
                "Image size exceeds partition limit in {}"
                .format(self.part_name))
            sys.exit(1)
        if image_nose_sum > self.size:
            logging.error(
                "Image size exceeds partition limit in {}"
                .format(self.part_name))
            sys.exit(1)


def convertJSON(partition_list) -> list:
    partitions_json = {}
    for partition in partition_list:
        part_conf = {}
        part_conf['depends'] = []
        part_conf['components'] = partition.components
        part_conf['components_nose'] = partition.components_nose
        if len(partition.depends) != 0:
            for depend in partition.depends:
                part_conf['depends'].append(depend + '_' +
                                            partition
                                            .part_name.split('_')[-1])
        part_conf['raw_img_list'] = partition.raw_img_list
        part_conf['base_name'] = partition.base_name
        part_conf['part_num'] = partition.part_num
        part_conf['start'] = partition.start
        part_conf['end'] = partition.end
        part_conf['size'] = partition.size
        part_conf['medium'] = partition.medium
        part_conf['fs_type'] = partition.fstype
        part_conf['nose_support'] = partition.nose_support
        part_conf['part_type'] = partition.part_type
        part_conf['is_rootfs'] = partition.is_rootfs
        part_conf['part_type_guid'] = partition.part_type_guid
        part_conf['pre_cmd'] = partition.pre_cmd
        part_conf['post_cmd'] = partition.post_cmd
        part_conf['ota_update_mode'] = partition.ota_update_mode
        part_conf['ota_is_update'] = partition.ota_is_update
        part_conf['magic'] = partition.magic
        part_conf['have_anti_ver'] = partition.have_anti_ver
        part_conf['load_addr'] = partition.load_addr
        part_conf['entry_addr'] = partition.entry_addr
        part_conf['encrypt_type'] = partition.encrypt_type
        part_conf['ota_more_image'] = partition.ota_more_image

        partitions_json[partition.part_name] = part_conf

    return partitions_json


def get_sys_ver() -> str:
    ver_file = g_env.etc_file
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
        self.emmc_cur_start = g_env.mmc_ufs_erase_size
        self.nor_align = g_env.nor_erase_size
        self.emmc_align = g_env.mmc_ufs_erase_size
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
        part_size = self.nor_partitions_list[-1].size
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
        part_size = self.emmc_partitions_list[-1].size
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
    size = trans_unit(_size, 'b', g_env.blk_sz)
    end = start + size - 1

    return end, size


def _parse(_conf_d, gpt_path, gpt_out_file=g_env.out_gpt_config) -> dict:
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
        part_config_file = gpt_path + "/sub_config/" + key + ".json"
        try:
            with open(part_config_file, "r") as f:
                part_all_conf = json.load(f)
            if not part_all_conf.get(attr, None):
                raise OSError("config {} not in {}".format(
                    attr, part_config_file))
            parttion_table.append_part(part_name, part_all_conf[attr])
        except OSError as e:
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


def parse_conf(config_path, gpt_out_file=g_env.out_gpt_config) -> dict:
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
        conf_d = parse_conf(g_env.gpt_config, g_env.out_gpt_config)
    else:
        conf_d = parse_conf(g_env.gpt_recovery_config,
                            g_env.out_gpt_recovery_config)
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
        logging.error(part, "not in ", g_env.gpt_config)
        sys.exit()
    if attribute == "components" or attribute == "components_nose":
        for res in result:
            print(res.split(':')[0])
    else:
        print(result)
    return result


def get_mtd_patrs():
    conf_d = parse_conf(g_env.gpt_config)
    nor_conf = conf_d['nor']
    mtd_ids = "nor0"
    mtd_patrs = "mtdparts=" + mtd_ids + ":"
    for part_name, part_conf in nor_conf.items():
        part_size = trans_unit(str(part_conf['size']), "m", g_env.blk_sz)
        if (part_size != 0):
            part_size = str(part_size) + "m"
        else:
            part_size = trans_unit(str(part_conf['size']), "k", g_env.blk_sz)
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
            parse_conf(g_env.gpt_config, g_env.out_gpt_config)
            parse_conf(g_env.gpt_recovery_config,
                       g_env.out_gpt_recovery_config)
        elif opt == "-m":
            get_mtd_patrs()
        else:
            usage()
            sys.exit(1)


if __name__ == '__main__':
    logging.basicConfig(format='{}:%(levelname)s:%(message)s'.format(
        sys.argv[0]), level='ERROR')
    main(sys.argv)
