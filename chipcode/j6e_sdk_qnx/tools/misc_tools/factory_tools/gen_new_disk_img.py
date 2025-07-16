#!/usr/bin/env python3
import getopt
import os
import sys
import json
import logging
import shutil

LOGGING_FILE_NAME = "./gen_new_disk_img.log"
MAX_BUFFER_100M = 100 * 1024 * 1024

def usage():
    print("Usage: gen_new_disk_img.py -m <img_name>")
    print("img_name=asw, vbmeta, all.")
    print("(e.g.) generate disk.img with new asw.img/vbmeta.img/map.img, run \"partitions.py -m asw/vbmeta/map\"")
    print("(e.g.) generate disk.img with new asw.img, vbmeta.img and map.img run \"partitions.py -m all\"")
    print("After running, gen_new_disk_img.log will be generated in pwd, you can check to acquire information.")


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
        self.blk_sz = 512
        self.nor_erase_size = 262144
        self.mmc_ufs_erase_size = 524288
        self.image_out_dir = "."
        self.disk_image_out_dir = "./disk"
        self.recovery_image_out_dir = "./recovery_img"
        self.gpt_config = "./j6e-gpt-midtrim.json"
        self.out_gpt_config = "./j6e-gpt-midtrim_out.json"
        self.gpt_recovery_config = "./recovery_img/j6e-gpt-midtrim-recovery.json"
        self.out_gpt_recovery_config = "./recovery_img/j6e-gpt-midtrim-recovery_out.json"

g_env = env_setup()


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
        self.is_skip_resize2fs = False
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
                # image_size = trans_unit(image_size, 'b', g_env.blk_sz)
                image_size = int(image_size)
                image = image.split(':')[0] + ":" + str(image_size)
                image_sum += image_size
                self.components.append(image)
        if part_conf.get('components_nose', None):
            for image in part_conf['components_nose']:
                image_nose_size = image.split(':')[1]
                # image_nose_size = \
                #     trans_unit(image_nose_size, 'b', g_env.blk_sz)
                image_nose_size = int(image_nose_size)
                image = image.split(':')[0] + ":" + str(image_nose_size)
                image_nose_sum += image_nose_size
                self.components_nose.append(image)
        if part_conf.get('raw_img_list', None):
            for raw_img in part_conf['raw_img_list']:
                parts = raw_img.split(':')
                raw_img_suffix = parts[2] if len(parts) > 2 else ""
                raw_img_size = raw_img.split(':')[1]
                # raw_img_size = \
                #     trans_unit(raw_img_size, 'b', g_env.blk_sz)
                raw_img_size = int(raw_img_size)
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
        if part_conf.get('is_skip_resize2fs', None):
            self.is_skip_resize2fs = part_conf['is_skip_resize2fs']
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
            self.encrypt_type = part_conf['encrypt_type']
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
        part_conf['depends'] = partition.depends
        part_conf['components'] = partition.components
        part_conf['components_nose'] = partition.components_nose
        # if len(partition.depends) != 0:
        #     for depend in partition.depends:
        #         part_conf['depends'].append(depend + '_' +
        #                                     partition
        #                                     .part_name.split('_')[-1])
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
        part_conf['is_skip_resize2fs'] = partition.is_skip_resize2fs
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
        # global_conf['sys_version'] = get_sys_ver()
        self.part_global = global_conf
        # self.backup_slot_count = self.part_global['backup_slot_count']
        self.AB_part_a = self.part_global['AB_part_a']
        self.AB_part_b = self.part_global['AB_part_b']
        self.BAK_part_bak = self.part_global['BAK_part_bak']
        self.backup_dir = self.part_global['backup_dir']

    def _append_part(self, part_name, part_conf) -> None:
        logging.info(f"medium: {part_conf['medium']}")
        if part_conf.get("medium", None) and part_conf['medium'] == "emmc":
            self._append_emmc(part_name, part_conf)
        elif part_conf.get("medium", None) and part_conf['medium'] == "nor":
            self._append_nor(part_name, part_conf)
        else:
            logging.error("{} is not supported on partition {}".format(
                part_conf['medium'], part_name))
            sys.exit(1)

    def append_part(self, part_name, part_conf) -> None:
        # part_conf['base_name'] = part_name
        logging.info(f"part_name: {part_name}")
        # if part_conf.get("part_type", None) and part_conf['part_type'] == "AB":
        #     part_name_A = part_name + self.AB_part_a
        #     self._append_part(part_name_A, part_conf)
        #     part_name_B = part_name + self.AB_part_b
        #     self._append_part(part_name_B, part_conf)
        # elif (part_conf.get("part_type", None) and
        #       part_conf['part_type'] == "BAK"):
        #     self._append_part(part_name, part_conf)
        #     bak_part_name = part_name + self.BAK_part_bak
        #     logging.info(f"bak_part_name: {bak_part_name}")
        #     self._append_part(bak_part_name, part_conf)

        #     # TODO There is currently only one bak partition,
        #     # remove the bak partition count

        #     # for i in range(1, self.backup_slot_count):
        #     #     bak_part_name = part_name + self.BAK_part_bak + str(i)
        #     #     self._append_part(bak_part_name, part_conf)
        # else:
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
    # size = trans_unit(_size, 'b', g_env.blk_sz)
    size = int(_size)
    end = start + size - 1

    return end, size


def _parse(_conf_d, gpt_path, gpt_out_file=g_env.out_gpt_config) -> dict:
    parttion_table = Partition_Table()
    conf_d = {}
    for key, attr in _conf_d.items():
        if key == "global":
            parttion_table.append_global_config(attr)
            continue
        # part_name = key
        if "PA_" in key or "PB_" in key:
            key = key[3:]
        part_config_file = gpt_path + "/j6e-gpt-midtrim.json"
        try:
            # with open(part_config_file, "r") as f:
            #     part_all_conf = json.load(f)
            tmp_conf_d = _conf_d[key]
            for key2, attr2 in tmp_conf_d.items():
                part_name = key2
                parttion_table.append_part(part_name, attr2)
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
    with open(config_path, 'r') as ff:
        conf_d = json.load(ff)
    return _parse(conf_d, os.path.dirname(config_path), gpt_out_file)


class Prepare_img():
    def __init__(self, config_path, recovery_config_path) -> None:
        self.gpt_main_img = (g_env.image_out_dir + "/" + "gpt_main.img")
        self.gpt_main_ufs_img = (g_env.image_out_dir + "/" +
                                 "gpt_main_ufs.img")
        self.gpt_recovery_ufs = (g_env.recovery_image_out_dir + "/" +
                                 "gpt_recovery_ufs.img")
        self.gpt_recovery_ufs_backup = (g_env.recovery_image_out_dir + "/" +
                                        "gpt_recovery_ufs_backup.img")
        self.gpt_backup_img = (g_env.image_out_dir + "/" + "gpt_backup.img")
        self.gpt_backup_ufs_img = (g_env.image_out_dir + "/" +
                                   "gpt_backup_ufs.img")
        self.fpt_img = (g_env.image_out_dir + "/" + "fpt.img")
        self.fpt_img_mx25 = (g_env.image_out_dir + "/" + "fpt_mx25.img")
        self.fpt_nose_img = (g_env.image_out_dir + "/" + "fpt_nose.img")
        self.ufs_img = (g_env.disk_image_out_dir + "/" + "ufs_disk.img")
        self.ufs_recovery_img = (g_env.recovery_image_out_dir + "/" +
                                 "ufs_recovery.img")
        self.nor_img = (g_env.disk_image_out_dir + "/" + "flash_disk.img")
        self.nor_nose_img = (g_env.disk_image_out_dir + "/" +
                             "flash_disk_nose.img")
        self.nor_img_mx25 = (g_env.disk_image_out_dir + "/" +
                             "flash_disk_mx25.img")
        self.nor_recovery_img = (g_env.recovery_image_out_dir + "/" +
                                 "flash_recovery.img")

        self.recovery_img_path = (g_env.image_out_dir + "/recovery_img")

        self.conf_d = parse_conf(config_path, g_env.out_gpt_config)
        self.recovery_conf_d = parse_conf(recovery_config_path,
                                          g_env.out_gpt_recovery_config)

        self.sets = {}

    def partition_post_cmd(self):
        all_files = os.listdir(g_env.image_out_dir)
        patterns = ['flash_disk_nose.img',
                    'flash_disk.img',
                    'MCU.img']
        for file in all_files:
            if any(fnmatch.fnmatch(file, pattern) for pattern in patterns):
                source_file = os.path.join(g_env.image_out_dir, file)
                os.remove(source_file)

        if not os.path.exists(self.recovery_img_path):
            os.mkdir(self.recovery_img_path)
        all_files = os.listdir(g_env.image_out_dir)
        patterns = ['*_r.img', '*recovery*', '*_r_*']
        for file in all_files:
            if any(fnmatch.fnmatch(file, pattern) for pattern in patterns):
                source_file = os.path.join(g_env.image_out_dir, file)
                if os.path.exists(os.path.join(self.recovery_img_path, file)):
                    os.remove(os.path.join(self.recovery_img_path, file))
                shutil.move(source_file, self.recovery_img_path)

        if not os.path.exists(self.disk_path):
            os.mkdir(self.disk_path)
        all_files = os.listdir(g_env.image_out_dir)
        patterns = ['*disk*']
        for file in all_files:
            if any(fnmatch.fnmatch(file, pattern) for pattern in patterns):
                source_file = os.path.join(g_env.image_out_dir, file)
                if os.path.exists(os.path.join(self.disk_path, file)):
                    os.remove(os.path.join(self.disk_path, file))
                shutil.move(source_file, self.disk_path)

        if not os.path.exists(self.ota_signed_img_path):
            os.mkdir(self.ota_signed_img_path)
        all_files = os.listdir(g_env.image_out_dir)
        patterns = ['*signed*']
        for file in all_files:
            if any(fnmatch.fnmatch(file, pattern) for pattern in patterns):
                source_file = os.path.join(g_env.image_out_dir, file)
                if os.path.exists(os.path.join(self.ota_signed_img_path,
                                               file)):
                    os.remove(os.path.join(self.ota_signed_img_path, file))
                shutil.move(source_file, self.ota_signed_img_path)

        ota_file_list = [
            os.path.join(g_env.image_out_dir,
                         os.path.basename(g_env.gpt_config)),
            os.path.join(g_env.src_ota_tools, 'mk_otapackage.py'),
            os.path.join(g_env.src_ota_tools, 'ota_pack_tool.sh'),
            os.path.join(g_env.src_ota_tools, 'keys/private_key.pem'),
            os.path.join(g_env.src_ota_tools, 'ota_diff_tool/hdiffz'),
            os.path.join(g_env.src_ota_tools, 'ota_diff_tool/hpatchz'),
            os.path.join(self.ota_process_dir, 'ota_process'),
        ]

        if os.path.isdir(self.ota_tools_out_path):
            shutil.rmtree(self.ota_tools_out_path)
        os.mkdir(self.ota_tools_out_path)
        for file in ota_file_list:
            if os.path.exists(file):
                shutil.copy2(file, self.ota_tools_out_path)

    def make_disk_img(self, disk_conf, medium, replace_part):
        if medium == "ufs":
            disk_img = self.ufs_img
            f = open(self.ufs_img, 'rb+')
            with open(self.gpt_main_ufs_img, 'rb') as ff:
                f.write(ff.read())
        elif medium == "ufs_recovery":
            disk_img = self.ufs_recovery_img
            f = open(self.ufs_recovery_img, 'rb+')
            with open(self.gpt_recovery_ufs, 'rb') as ff:
                f.write(ff.read())
        else:
            logging.error("medium {} error", medium)
            sys.exit(-1)

        part_no = 1
        logging.info(f"searching part: {replace_part}")
        for part_name, part_conf in disk_conf.items():
            if replace_part != part_conf['base_name']:
                part_no += 1
                logging.info(f"now: {part_conf['base_name']}, next...")
                continue
            logging.info(f"searching part img: {replace_part}.img")
            if medium == "ufs_recovery":
                sub_img = g_env.recovery_image_out_dir + "/" + part_conf['base_name'] + \
                    ".img"
            else:
                sub_img = g_env.image_out_dir + "/" + part_conf['base_name'] + \
                    ".img"

            logging.info(f"sub img: {sub_img}, start {part_conf['start']}")

            f.seek(part_conf['start'])
            if os.path.isfile(sub_img):
                sub_img_size = os.path.getsize(sub_img)
                logging.info(f"sub img size: {sub_img_size}, part size {part_conf['size']}")
                if sub_img_size > part_conf['size']:
                    logging.error("{} size {} is larger then part size {}\
                                  ".format(sub_img, sub_img_size,
                                           part_conf['size']))
                    sys.exit(-1)
                logging.info(f"{part_name}.img is filled to \
                            {os.path.basename(disk_img)}".replace("    ", ""))
                with open(sub_img, 'rb') as ff:
                    while True:
                        buf = ff.read(MAX_BUFFER_100M)
                        logging.info(f"read buf size: {len(buf)}")
                        if buf:
                            f.write(buf)
                            with open("./boot_r_gen.bin", 'wb') as fff:
                                fff.write(buf)
                        else:
                            break
            else:
                logging.error(f"{sub_img} is not found !!!")
                sys.exit(-1)
            part_no += 1

        f.close()

        logging.info(f"{disk_img} make success")

    def make_img(self, part):
        if part == "all":
            self.make_disk_img(self.conf_d['emmc'], "ufs", "asw")
            self.make_disk_img(self.conf_d['emmc'], "ufs", "vbmeta")
            self.make_disk_img(self.conf_d['emmc'], "ufs", "map")
        elif "_r" in part:
            self.make_disk_img(self.recovery_conf_d['emmc'], "ufs_recovery", part)
        else:
            self.make_disk_img(self.conf_d['emmc'], "ufs", part)
        # self.partition_post_cmd()


def main(argv):
    try:
        opts, args = getopt.getopt(argv[1:], "hs:m:", ["help"])
    except getopt.GetoptError:
        usage()
        sys.exit(2)

    for opt, arg in opts:
        if opt in ("-h", "--help"):
            usage()
            sys.exit()
        elif opt == "-m":
            try:
                prepare_img = Prepare_img(g_env.gpt_config, g_env.gpt_recovery_config)
                prepare_img.make_img(arg)
                print("generate new disk img success!")
                print("gen_new_disk_img.log is generated in {}, you can check to acquire information.".format(os.getcwd()))
            except (BaseException, Exception) as e:
                logging.error(e)
                logging.error(e.__traceback__.tb_frame.f_globals["__file__"])
                logging.error(e.__traceback__.tb_lineno)
                if os.path.isfile(LOGGING_FILE_NAME):
                    with open(LOGGING_FILE_NAME, 'r') as f:
                        print(f.read())
                sys.exit(-1)
        else:
            usage()
            sys.exit()


if __name__ == '__main__':
    logging.basicConfig(level=logging.INFO,
                        filename=LOGGING_FILE_NAME,
                        filemode="w",
                        format="%(asctime)s - %(filename)s - %(funcName)s \
                                - %(levelname)s - %(message)s"
                        .replace('    ', ''))
    main(sys.argv)
