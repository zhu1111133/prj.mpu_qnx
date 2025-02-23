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

from gen_gpt import creat_gpt_img
from GPTParse import parse_conf
from pack_flash_img import HBImg
from core_utils import is_newer

MAX_BUFFER_100M = 100 * 1024 * 1024


def usage():
    print("Usage: partitions.py -m <part_name>")
    print("part_name=uboot_*, boot_*, disk ... etc.")
    print("(e.g.) make disk.img, run \"partitions.py -m disk\"")


def run_shell(cmdline):
    logging.info(f"CMD: \"{cmdline}\"")
    done_proc = subprocess.run(
        cmdline, shell=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if done_proc.returncode != 0:
        logging.error(f"{cmdline} run failed")
        logging.info("\n" + done_proc.stdout.decode('utf-8'))
        raise ValueError(
            f"\"{cmdline}\" run failed, returncode \
                {done_proc.returncode}".replace('\t', '    ')
            .replace('  ', ''))
    logging.info("\n" + done_proc.stdout.decode('utf-8'))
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


class BBProgress(progressbar.ProgressBar):
    def __init__(self, msg, maxval, widgets=None, extrapos=-1,
                 resize_handler=None):
        self.msg = msg
        self.extrapos = extrapos
        self.maxval = maxval
        if not widgets:
            widgets = [progressbar.Percentage(), ' ',
                       progressbar.Bar('#'), ' ', progressbar.Timer()]
            self.extrapos = 4

        if resize_handler:
            self._resize_default = resize_handler
        else:
            self._resize_default = signal.getsignal(signal.SIGWINCH)
        progressbar.ProgressBar.__init__(
            self, maxval=maxval, widgets=[self.msg + ": "] + widgets,
            fd=sys.stdout)

    def _handle_resize(self, signum=None, frame=None):
        progressbar.ProgressBar._handle_resize(self, signum, frame)
        if self._resize_default:
            self._resize_default(signum, frame)

    def updateFooter(self, pa_name, value):
        self.setmessage(f"Current pack {pa_name} ({value} of {self.maxval})")
        progressbar.ProgressBar.update(self, value)

    def finish(self, success=True, done_task=0):
        if not success:
            self.setmessage(
                f"image pack failed ({done_task} of {self.maxval})")
        else:
            self.setmessage(
                f"all image pack done ({self.maxval} of {self.maxval})")
        progressbar.ProgressBar.finish(self)
        if self._resize_default:
            signal.signal(signal.SIGWINCH, self._resize_default)

    def setmessage(self, msg):
        self.msg = msg
        self.widgets[0] = msg

    def setextra(self, extra):
        if self.extrapos > -1:
            if extra:
                extrastr = str(extra)
                if extrastr[0] != ' ':
                    extrastr = ' ' + extrastr
            else:
                extrastr = ''
            self.widgets[self.extrapos] = extrastr

    def _need_update(self):
        # We always want the bar to print when update() is called
        return True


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

        self.target_deploy = os.getenv('TARGET_DEPLOY_DIR')
        self.gpt_path = self.target_deploy + "/gpt"
        self.gpt_config = os.getenv('GPT_CONFIG')
        self.gpt_recovery_config = os.getenv('GPT_RECOVERY_CONFIG')
        self.src_ota_tools = os.getenv('SRC_OTA_TOOLS_DIR')
        self.make_ext4fs = os.getenv('MKEXT4FS_BINARY')
        self.image_out_dir = os.getenv('PRODUCT_IMAGE_DIR')
        self.deploy_otapack_dir = os.getenv('DEPLOY_OTAPACK_DIR')
        self.host_anti_ver = os.getenv('HOST_ANTIROLLBACK_VER')
        self.part_ia_mode = os.getenv('PART_CRYPT_IA_MODE')
        self.part_ia_key = os.getenv('PART_CRYPT_IA_KEY')
        self.part_sign_key = os.getenv('PART_SIGN_KEY')
        self.part_keyimage_sm4_key = os.getenv('PART_KEYIMAGE_HEADER_SM4_KEY')
        self.part_keyimage_r_sm4_key = os.getenv(
                'PART_KEYIMAGE_R_HEADER_SM4_KEY')
        self.part_sbl_sm4_key = os.getenv('PART_SBL_HEADER_SM4_KEY')
        self.part_keyimage_aes_key = os.getenv('PART_KEYIMAGE_HEADER_AES_KEY')
        self.part_keyimage_r_aes_key = os.getenv(
                'PART_KEYIMAGE_R_HEADER_AES_KEY')
        self.part_keyimage_ohp_aes_key = os.getenv(
                'PART_KEYIMAGE_OHP_HEADER_AES_KEY')
        self.enc_mode = os.getenv('PART_MISC_ENC_MODE')
        self.part_sbl_aes_key = os.getenv('PART_SBL_HEADER_AES_KEY')
        self.part_sbl_r_aes_key = os.getenv('PART_SBL_R_HEADER_AES_KEY')
        self.part_sbl_r_sm4_key = os.getenv('PART_SBL_R_HEADER_SM4_KEY')
        self.nor_erase_size = int(os.getenv('NOR_ERASE_SIZE'))
        self.nor_img_split_size = int(os.getenv('NOR_IMG_SPLIT_SIZE'))
        self.nor_img_sign_size = int(os.getenv('NOR_IMG_SIGN_SIZE'))
        self.nor_img_header_support = os.getenv('NOR_IMG_HEADER_SUPPORT')
        self.gpt_config = os.getenv('GPT_CONFIG')
        self.out_gpt_config = os.getenv(
            'PRODUCT_IMAGE_DIR') + "/" + os.path.basename(self.gpt_config)
        self.gpt_recovery_config = os.getenv('GPT_RECOVERY_CONFIG')
        self.out_gpt_recovery_config = (os.getenv(
            'PRODUCT_IMAGE_DIR') + "/" +
            os.path.basename(self.gpt_recovery_config))
        self.is_kms_enabled = os.getenv('PART_BUILD_WITH_KMS_KEYS')

g_env = env_setup()


def is_update_image(part_name, components, out_img):
    if not components:
        logging.warning("part image {} is empty".format(part_name))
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


def create_link(part_name, part_conf, global_conf, out_img):
    # AB and BAK part link
    if part_conf.get('part_type', None):
        if (part_conf['part_type'] == "AB" and
                global_conf['AB_part_a'] in part_name):
            out_img_b = g_env.image_out_dir + "/" + \
                part_name.replace(
                    global_conf['AB_part_a'],
                    global_conf['AB_part_b']) + ".img"
            if os.path.islink(out_img_b):
                os.remove(out_img_b)
            os.symlink(out_img.split('/')[-1], out_img_b)
            logging.info(f"{out_img_b} make success")
        elif (part_conf['part_type'] == "BAK" and
              part_name.endswith(global_conf['BAK_part_bak'] + str(0))):
            for i in range(1, global_conf['backup_part_num']):
                out_img_bak = g_env.image_out_dir + "/" + \
                    part_name[:-5] + global_conf['BAK_part_bak'] + \
                    str(i) + ".img"
                if os.path.islink(out_img_bak):
                    os.remove(out_img_bak)
                os.symlink(out_img.split('/')[-1], out_img_bak)
                logging.info(f"{out_img_bak} make success")


def gen_img_from_raw_list(part_name, part_conf):
    """
    @description: make raw images from raw_img_list
    ---------
    @param:
        part_name: part name
        part_conf: part attribute
    -------
    @Returns: None
    -------
    """
    for raw_img in part_conf['raw_img_list']:
        parts = raw_img.split(':')
        raw_img_suffix = "_" + parts[2] if len(parts) > 2 else ""
        out_img = g_env.image_out_dir + "/" + part_conf['base_name'] \
            + raw_img_suffix + ".img"
        if not os.path.exists(g_env.image_out_dir):
            os.makedirs(g_env.image_out_dir)

        if os.path.isfile(out_img) and part_conf['medium'] == "nor":
            os.remove(out_img)

        if not is_update_image(part_name, part_conf['raw_img_list'], out_img):
            logging.info(f"part image {part_name} not update")
            return

        with open(out_img, "wb") as f_out:
            offset = 0
            raw_img_path = os.path.expandvars(raw_img.split(':')[0])
            if not os.path.isfile(raw_img_path):
                logging.warning("not have " + raw_img_path)
                sys.exit(-1)
            raw_img_size = os.path.getsize(raw_img_path)
            if raw_img_size > part_conf['size']:
                logging.error("{} size {} is larger then part size {}\
                              ".format(raw_img_path, raw_img_size,
                                       part_conf['size']))
                sys.exit(-1)

            with open(raw_img_path, "rb") as f_in:
                f_out.seek(offset)
                f_out.write(f_in.read())
        logging.debug(out_img, " make success")


def gen_img_from_components(part_name, part_conf, components_type, suffix=''):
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
    out_img = g_env.image_out_dir + "/" + part_conf['base_name'] \
        + suffix + ".img"
    if not os.path.exists(g_env.image_out_dir):
        os.makedirs(g_env.image_out_dir)

    if os.path.isfile(out_img) and part_conf['medium'] == "nor":
        os.remove(out_img)

    if not is_update_image(part_name, part_conf[components_type], out_img):
        logging.info(f"part image {part_name} not update")
        return

    with open(out_img, "wb") as f_out:
        # part_size = part_conf['size']
        # fill_img(f_out, part_size)
        offset = 0
        for sub_img in part_conf[components_type]:
            sub_img_path = os.path.expandvars(sub_img.split(':')[0])
            sub_img_size = int(sub_img.split(':')[1])
            if not os.path.isfile(sub_img_path):
                logging.warning("no" + sub_img_path)
                continue
            with open(sub_img_path, "rb") as f_in:
                f_out.seek(offset)
                f_out.write(f_in.read())
            offset += sub_img_size
    out_img_size = os.path.getsize(out_img)
    if out_img_size > part_conf['size']:
        logging.error("{} size {} is larger then part size {} \
                      ".format(out_img, out_img_size,
                               part_conf['size']))
        sys.exit(-1)

    logging.debug(out_img, " make success")


def gen_img_raw(part_name, part_conf, global_conf):
    """
    @description: make raw image(part type is none)
    ---------
    @param:
        part_name: part name
        part_conf: part attribute
    -------
    @Returns: None
    -------
    """
    if part_conf['raw_img_list']:
        gen_img_from_raw_list(part_name, part_conf)  

    if part_conf['components']:
        gen_img_from_components(part_name, part_conf, "components")

    if part_conf['components_nose']:
        gen_img_from_components(part_name, part_conf, "components_nose",
                                "_nose")

    return


def gen_img_fs(part_name, part_conf, global_conf):
    """
    @description: make image (part type is not none) eg. ext4/vfat
    ---------
    @param:
        part_name: part name
        part_conf: part attribute
    -------
    @Returns: None
    -------
    """
    if part_conf['is_rootfs']:
        return

    out_img = g_env.image_out_dir + "/" + part_conf['base_name'] + ".img"
    if not os.path.exists(g_env.image_out_dir):
        os.makedirs(g_env.image_out_dir)

    if not is_update_image(part_name, part_conf['components'], out_img):
        logging.info(f"part image {part_name} not update")
        return

    if len(part_conf['components']) != 1:
        logging.error("components error in part {}".format(part_name))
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
        run_shell(cmd)
        cmd = [f"resize2fs -M {out_img}"]
        run_shell(cmd)
    elif part_conf['fs_type'] == "fat16":
        cmd = [f"mkfs.vfat -F 16 {out_img} -C \
{(part_conf['size'] // 1024 - 128)}"]
        run_shell(cmd)
        cmd = [f"mcopy -s -v -i {out_img} {file_dir}* ::"]
        run_shell(cmd)
    else:
        logging.error("current part type {} not support".format(
            part_conf['fs_type']))
        return

    # create_link(part_name, part_conf, global_conf, out_img)
    logging.debug(out_img, " make success")


def add_header_to_flash_img(part_conf, out_img, secure=False):
    flash_tool = HBImg()
    part_header_key = None
    encrypt_type = 'SM4-GCM'
    if part_conf['base_name'] != "HSM_FW" and \
       part_conf['base_name'] != "HSM_RCA" and \
       part_conf['base_name'] != "misc":

        load_addr = int(part_conf['load_addr'], 16) \
            if part_conf['load_addr'] else 0
        entry_addr = int(part_conf['entry_addr'], 16) \
            if part_conf['entry_addr'] else 0

        if part_conf.get('encrypt_type', None):
            encrypt_type = part_conf['encrypt_type']

        if (secure is True):
            if part_conf['base_name'] == "SBL":
                if encrypt_type == "aes256":
                    part_header_key = g_env.part_sbl_aes_key
                else:
                    part_header_key = g_env.part_sbl_sm4_key
            if part_conf['base_name'] == "SBL_r":
                if encrypt_type == "aes256":
                    part_header_key = g_env.part_sbl_r_aes_key
                else:
                    part_header_key = g_env.part_sbl_r_sm4_key
            if part_conf['base_name'] == "keyimage":
                if encrypt_type == "aes128":
                    part_header_key = g_env.part_keyimage_aes_key
                else:
                    part_header_key = g_env.part_keyimage_sm4_key

            if part_conf['base_name'] == "keyimage_ohp":
                if encrypt_type == "aes128":
                    part_header_key = g_env.part_keyimage_ohp_aes_key
                else:
                    return

            if part_conf['base_name'] == "keyimage_r":
                if encrypt_type == "aes128":
                    part_header_key = g_env.part_keyimage_r_aes_key
                else:
                    part_header_key = g_env.part_keyimage_r_sm4_key

        flash_tool.align_img(out_img, 16)
        flash_tool.add_header(out_img, part_conf['size'],
                              part_conf['magic'],
                              int(g_env.host_anti_ver),
                              load_addr, entry_addr,
                              part_header_key,
                              int(g_env.part_ia_mode),
                              g_env.part_ia_key,
                              encrypt_type,
                              g_env.is_kms_enabled)


def add_header_and_align(part_conf):
    flash_tool = HBImg()

    if (part_conf['components']):
        out_img = g_env.image_out_dir + "/" + part_conf['base_name'] + ".img"
        if os.path.exists(out_img):
            if g_env.enc_mode == "fips":
                if part_conf['base_name'] == "keyimage":
                    ohp_key_img = g_env.image_out_dir + "/" + \
                            part_conf['base_name'] + "_ohp.img"
                    shutil.copyfile(out_img, ohp_key_img)
            if g_env.nor_img_header_support == "true":
                add_header_to_flash_img(part_conf, out_img, True)
            flash_tool.align_img(out_img, g_env.nor_erase_size)
        else:
            logging.warning(f"{out_img} is not exist")

        if g_env.enc_mode == "fips":
            if part_conf['base_name'] == "keyimage":
                part_conf['base_name'] = "keyimage_ohp"
                if g_env.nor_img_header_support == "true":
                    add_header_to_flash_img(part_conf, ohp_key_img, True)
                flash_tool.align_img(ohp_key_img, g_env.nor_erase_size)
                part_conf['base_name'] = "keyimage"

    if (part_conf['raw_img_list']):
        for raw_img in part_conf['raw_img_list']:
            parts = raw_img.split(':')
            raw_img_suffix = "_" + parts[2] if len(parts) > 2 else ""
            out_img = g_env.image_out_dir + "/" + part_conf['base_name'] \
                + raw_img_suffix + ".img"
            if os.path.exists(out_img):
                if g_env.nor_img_header_support == "true":
                    add_header_to_flash_img(part_conf, out_img, True)
                flash_tool.align_img(out_img, g_env.nor_erase_size)
            else:
                logging.warning(f"{out_img} is not exist")

    if (part_conf["nose_support"]):
        out_img = g_env.image_out_dir + "/" \
                + part_conf['base_name'] + "_nose.img"
        if os.path.exists(out_img):
            if g_env.nor_img_header_support == "true":
                add_header_to_flash_img(part_conf, out_img)
            flash_tool.align_img(out_img, g_env.nor_erase_size)
        else:
            logging.warning(f"{out_img} is not exist")


class Prepare_img():
    """
    @description: make image class, it can make mbr.bin/gpt_main.img/
        single partition image and disk image.
    ---------
    @param: partition table path
    -------
    @Returns: None
    -------
    """

    def __init__(self, config_path, recovery_config_path) -> None:
        self.gpt_main_img = (g_env.image_out_dir + "/" + "gpt_main.img")
        self.gpt_main_ufs_img = (g_env.image_out_dir + "/" +
                                 "gpt_main_ufs.img")
        self.gpt_recovery_emmc = (g_env.image_out_dir + "/" +
                                  "gpt_recovery_emmc.img")
        self.gpt_recovery_emmc_backup = (g_env.image_out_dir + "/" +
                                         "gpt_recovery_emmc_backup.img")
        self.gpt_recovery_ufs = (g_env.image_out_dir + "/" +
                                 "gpt_recovery_ufs.img")
        self.gpt_recovery_ufs_backup = (g_env.image_out_dir + "/" +
                                        "gpt_recovery_ufs_backup.img")
        self.gpt_backup_img = (g_env.image_out_dir + "/" + "gpt_backup.img")
        self.gpt_backup_ufs_img = (g_env.image_out_dir + "/" +
                                   "gpt_backup_ufs.img")
        self.fpt_img = (g_env.image_out_dir + "/" + "fpt.img")
        self.fpt_nose_img = (g_env.image_out_dir + "/" + "fpt_nose.img")
        self.emmc_img = (g_env.image_out_dir + "/" + "emmc_disk.img")
        self.emmc_recovery_img = (g_env.image_out_dir + "/" +
                                  "emmc_recovery.img")
        self.ufs_img = (g_env.image_out_dir + "/" + "ufs_disk.img")
        self.ufs_recovery_img = (g_env.image_out_dir + "/" +
                                 "ufs_recovery.img")
        self.nor_img = (g_env.image_out_dir + "/" + "flash_disk.img")
        self.nor_nose_img = (g_env.image_out_dir + "/" +
                             "flash_disk_nose.img")
        self.nor_recovery_img = (g_env.image_out_dir + "/" +
                                 "flash_recovery.img")

        self.recovery_img_path = (g_env.image_out_dir + "/recovery_img")
        self.ota_signed_img_path = (g_env.image_out_dir + "/ota_signed_img")
        self.ota_tools_out_path = (g_env.image_out_dir + "/ota_tools")
        self.ota_process_dir = (g_env.deploy_otapack_dir + "/tools")
        self.disk_path = (g_env.image_out_dir + "/disk")
        self.recovery_en = os.getenv('PART_RECOVERY_ENABLE')

        self.conf_d = parse_conf(config_path, g_env.out_gpt_config)
        self.recovery_conf_d = parse_conf(recovery_config_path,
                                          g_env.out_gpt_recovery_config)
        if not os.path.exists(g_env.image_out_dir):
            os.makedirs(g_env.image_out_dir)

        self.sets = {}

        self.bar = None
        self.done_task = 0
        self.total_task = 0

    def init_bar(self, total_task):
        self.total_task = total_task
        self.bar = BBProgress(msg="pack image tasks (0 of %s)" %
                              self.total_task, maxval=self.total_task)
        self.bar.start()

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

    def prepare_gpt(self, gpt_conf, gpt_recovery_conf):
        """
        @description: make gpt_main.img and gpt_backup.img. In function
            creat_gpt_img, mbr.bin is filled to gpt_main.img
        ---------
        @param: None
        -------
        @Returns: gpt_main.img data
        -------
        """
        self.bar.updateFooter("gpt", self.done_task)
        self.done_task += 2

        if gpt_conf.get('emmc', None):
            creat_gpt_img(gpt_conf['emmc'], self.gpt_main_img,
                          self.gpt_backup_img, 512)
            creat_gpt_img(gpt_conf['emmc'], self.gpt_main_ufs_img,
                          self.gpt_backup_ufs_img, 4096)
            if self.recovery_en == "y":
                creat_gpt_img(gpt_recovery_conf['emmc'],
                              self.gpt_recovery_emmc,
                              self.gpt_recovery_emmc_backup, 512)
                creat_gpt_img(gpt_recovery_conf['emmc'],
                              self.gpt_recovery_ufs,
                              self.gpt_recovery_ufs_backup, 4096)

        # tmp code
        cmac_key = None
        partition_mode = 0
        flash_tool = HBImg()

        if gpt_conf.get('nor', None):
            flash_tool.make_fpt(gpt_conf, gpt_recovery_conf, cmac_key,
                                "components", partition_mode, self.fpt_img)
            flash_tool.align_img(self.fpt_img, g_env.nor_erase_size)
            part_conf = gpt_conf['nor']['fpt']

            if gpt_conf['nor']['fpt']['nose_support']:
                flash_tool.make_fpt(gpt_conf, gpt_recovery_conf, cmac_key,
                                    "components_nose", partition_mode,
                                    self.fpt_nose_img)
                flash_tool.align_img(self.fpt_nose_img, g_env.nor_erase_size)
            if part_conf.get('post_cmd', None):
                post_cmd_array = part_conf.get('post_cmd', None)
                for command in post_cmd_array:
                    if run_shell(command).returncode != 0:
                        sys.exit(-1)

    def gen_img(self, part_name, part_conf, global_conf, is_all=False):
        """
        @description: make single partition image. It first checks whether
            the dependent image is completed. If not, it waits until the
            completion. if fs_conf is a script, first run this script to
            make initial image
        ---------
        @param:
            part_name: part name
            part_conf: part attribute
        -------
        @Returns: None
        -------
        """
        self.bar.updateFooter(part_conf['base_name'], self.done_task)
        self.done_task += 1

        if part_conf.get('part_type', None):
            if (part_conf['part_type'] == "AB" and
                    global_conf['AB_part_b'] in part_name):
                return
            elif part_conf['part_type'] == "BAK" and \
                    not part_name.endswith(global_conf['BAK_part_bak']):
                return
            elif part_conf['fs_type'] == "misc":
                return

        logging.info(f"start make {part_name}")

        if part_conf.get('pre_cmd', None):
            pre_cmd_array = part_conf.get('pre_cmd', None)
            for command in pre_cmd_array:
                run_shell(command)

        if (not part_conf["fs_type"] or
                part_conf["fs_type"] in ("none", "None")):
            gen_img_raw(part_name, part_conf, global_conf)
        elif part_conf['fs_type'] in ("ext4", "fat16"):
            gen_img_fs(part_name, part_conf, global_conf)
        else:
            logging.error(
                "build not support file system type {}".
                format(part_conf['fs_type']))

        if part_conf['medium'] == "nor":
            add_header_and_align(part_conf)

        if part_conf.get('post_cmd', None):
            post_cmd_array = part_conf.get('post_cmd', None)
            for command in post_cmd_array:
                run_shell(command)

        logging.info(f"{part_name} make success!")

    def toposort(self, parts):
        in_degrees = dict((u, 0) for u in parts)
        num = len(in_degrees)
        for u in parts:
            for v in parts[u]['depends']:
                in_degrees[v] += 1
        Q = [u for u in in_degrees if in_degrees[u] == 0]
        while Q:
            u = Q.pop()
            self.sets[u] = (parts[u])
            for v in parts[u]['depends']:
                in_degrees[v] -= 1
                if in_degrees[v] == 0:
                    Q.append(v)
        if len(self.sets) == num:
            return True
        else:
            return False

    def prepare_img(self, gpt_conf, part_name="all"):
        """
        @description: Open a thread pool and create images in parallel
        ---------
        @param: None
        -------
        @Returns: None
        -------
        """
        if self.recovery_en != "y" and gpt_conf == self.recovery_conf_d:
            return
        if (part_name == "nor"):
            parts = dict(gpt_conf['nor'])
        elif (part_name == "emmc"):
            parts = dict(gpt_conf['emmc'])
        elif (part_name == "all"):
            parts = dict(gpt_conf['nor'], **gpt_conf['emmc'])

        if not self.toposort(parts):
            logging.error("dependcy loop found")
            return
        part_list = list(self.sets.keys())[::-1]
        for part in part_list:
            try:
                self.gen_img(part, self.sets[part], gpt_conf['global'],
                             True)

                if part == "uboot_a":
                    self.done_task -= 1
                    self.gen_img("acore_cfg_a", self.sets["acore_cfg_a"],
                                 gpt_conf['global'],
                                 True)
                if part == "uboot_r":
                    self.done_task -= 1
                    self.gen_img("acore_cfg_r", self.sets["acore_cfg_r"],
                                 gpt_conf['global'],
                                 True)
            except BaseException as e:
                logging.error(e)
                sys.exit(-1)
        self.sets = {}

    def NumberOf1(self, n):
        count = 0
        while n & 0xffffffff != 0:
            count += 1
            n = n & (n-1)
        return count

    def alignment(self, medium):
        """
        @description: disk image 4k alignment, fill 0 or 1 at the
end of the image
        ---------
        @param: None
        -------
        @Returns: None
        -------
        """
        if medium == "emmc":
            disk_img = self.emmc_img
        elif medium == "ufs":
            disk_img = self.ufs_img
        elif medium == "nor":
            disk_img = self.nor_img
        elif medium == "nor_nose":
            disk_img = self.nor_nose_img
        else:
            logging.error("medium {} error", medium)
            sys.exit(-1)
        if not os.path.isfile(disk_img):
            return

        disk_size = os.path.getsize(disk_img)
        if self.NumberOf1(disk_size) == 1:
            return
        tmp_disk_size = disk_size
        count = 0
        while tmp_disk_size > 1:
            count += 1
            tmp_disk_size >>= 1

        bytes_count = 2 ** (count + 1) - disk_size
        if bytes_count != 0:
            with open(disk_img, 'ab') as ff:
                fill_img(ff, bytes_count)

    def gen_falsh_disk_mul(self, medium, disk_img, part_conf, suffix=""):
        """
        @description: make raw images from raw_img_list
        ---------
        @param:
            disk_img: disk name
            part_conf: part attribute
        -------
        @Returns: None
        -------
        """
        for raw_img in part_conf['raw_img_list']:
            parts = raw_img.split(':')
            raw_img_suffix = "_" + parts[2] if len(parts) > 2 else ""

            flash_disk_img = g_env.image_out_dir + "/" + "flash_disk" \
                + raw_img_suffix + suffix + ".img"
            flash_recovery_disk_img = g_env.image_out_dir + "/" \
                + "flash_disk_recovery" \
                + raw_img_suffix + ".img"
            flash_recovery_default_disk_img = g_env.image_out_dir + "/" \
                + "flash_recovery" + ".img"
            if medium == "nor_recovery":
                flash_disk_img = flash_recovery_disk_img

            part_img = g_env.image_out_dir + "/" + part_conf['base_name'] \
                + raw_img_suffix + ".img"

            if not os.path.exists(g_env.image_out_dir):
                os.makedirs(g_env.image_out_dir)

            # if os.path.isfile(flash_disk_img):
            #     os.remove(flash_disk_img)

            if raw_img_suffix.endswith('_b'):
                part_a_img = part_img.replace("_b.img", "_a.img")
                if not os.path.exists(part_a_img):
                    logging.error("ab img need a img ")
                    sys.exit(-1)
                continue
            part_b_img = None
            if raw_img_suffix.endswith('_a'):
                part_b_img = part_img.replace("_a.img", "_b.img")
                if not os.path.exists(part_b_img):
                    logging.error("ab img need b img ")
                    sys.exit(-1)
                file_b_size = os.path.getsize(part_b_img)
                if file_b_size > part_conf['size']:
                    logging.error("{} size {} is larger then part size {}\
                                  ".format(part_b_img, file_b_size,
                                           part_conf['size']))
                    sys.exit(-1)
                padding_b_data = b'\x00' * (part_conf['size'] - file_b_size)

            if not os.path.isfile(flash_disk_img):
                logging.info(f"{flash_disk_img} does not exist, creat a new one. part_img {part_img}")
                shutil.copyfile(disk_img, flash_disk_img)
            else:
                logging.info(f"{flash_disk_img} already exist, overwrite with target img {part_img}")
            if not medium == "nor_recovery" and \
                not os.path.isfile(flash_recovery_disk_img) and \
                self.recovery_en == "y":
                logging.info(f"{flash_recovery_disk_img} does not exist, use default. part_img {part_img}")
                shutil.copyfile(flash_recovery_default_disk_img, flash_recovery_disk_img)

            file_size = os.path.getsize(part_img)
            if file_size > part_conf['size']:
                logging.error("{} size {} is larger then part size {}\
                              ".format(part_img, file_size,
                                       part_conf['size']))
                sys.exit(-1)
            padding_data = b'\x00' * (part_conf['size'] - file_size)
            with open(flash_disk_img, "rb+") as f_out:
                if medium == "nor":
                    with open(part_img, "rb") as f_in:
                        date_to_write = f_in.read() + padding_data
                        if part_b_img :
                            with open(part_b_img, "rb") as f_b_in:
                                date_to_write += f_b_in.read() + \
                                                 padding_b_data
                        else:
                            date_to_write += date_to_write

                        if self.recovery_en == "y":
                            conf_d = self.conf_d['nor']
                            with open(flash_recovery_disk_img, "rb+") as f_r:
                                f_out.seek(conf_d['recovery']['start'])
                                f_out.write(f_r.read())

                        f_out.seek(part_conf['start'])
                        f_out.write(date_to_write)
                elif medium == "nor_recovery":
                    with open(part_img, "rb") as f_in:
                        date_to_write = f_in.read() + padding_data
                        f_out.seek(part_conf['start'])
                        f_out.write(date_to_write)
                else:
                    with open(part_img, "rb") as f_in:
                        date_to_write = f_in.read() + padding_data
                        date_to_write += date_to_write
                        f_out.seek(part_conf['start'])
                        f_out.write(date_to_write)
            f_in.close()
            f_out.close()
            logging.info(f"{flash_disk_img} make success")

    def make_disk_img(self, disk_conf, medium):
        """
        @description: make disk image
        ---------
        @param: None
        -------
        @Returns: None
        -------
        """
        if self.recovery_en != "y" and medium.endswith('recovery'):
            return
        self.bar.updateFooter(medium, self.done_task)
        if medium == "emmc":
            disk_img = self.emmc_img
            f = open(self.emmc_img, 'wb')
            with open(self.gpt_main_img, 'rb') as ff:
                f.write(ff.read())
        elif medium == "ufs":
            disk_img = self.ufs_img
            f = open(self.ufs_img, 'wb')
            with open(self.gpt_main_ufs_img, 'rb') as ff:
                f.write(ff.read())
        elif medium == "nor":
            disk_img = self.nor_img
            f = open(self.nor_img, 'wb')
            with open(self.fpt_img, 'rb') as ff:
                f.write(ff.read())
        elif medium == "nor_recovery":
            disk_img = self.nor_recovery_img
            f = open(self.nor_recovery_img, 'wb')
        elif medium == "emmc_recovery":
            disk_img = self.emmc_recovery_img
            f = open(self.emmc_recovery_img, 'wb')
            with open(self.gpt_recovery_emmc, 'rb') as ff:
                f.write(ff.read())
        elif medium == "ufs_recovery":
            disk_img = self.ufs_recovery_img
            f = open(self.ufs_recovery_img, 'wb')
            with open(self.gpt_recovery_ufs, 'rb') as ff:
                f.write(ff.read())
        else:
            logging.error("medium {} error", medium)
            sys.exit(-1)
        part_no = 1
        mcu_part_conf = []
        for part_name, part_conf in disk_conf.items():
            # if part_conf['raw_img_list'] and not mcu_part_conf:
            #     mcu_part_conf = part_conf
            if all((part_conf['raw_img_list'],
                (not (part_conf['part_type'] == "AB" and "_b" in part_name)),
                (not (part_conf['part_type'] == "BAK" and "_bak" in part_name)))):
                mcu_part_conf.extend([part_conf])
            if part_no != part_conf['part_num']:
                logging.error("{}: part number error".format(part_name))
                sys.exit(1)
            sub_img = g_env.image_out_dir + "/" + part_conf['base_name'] + \
                ".img"
            # if part_name == "recovery":
            #     logging.info("The partitions until recovery has been filled")
            #     break
            f.seek(part_conf['start'])
            if os.path.isfile(sub_img):
                sub_img_size = os.path.getsize(sub_img)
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
                        if buf:
                            f.write(buf)
                        else:
                            break
                if part_name == "map":
                    logging.info("The partitions until app has been filled")
                    break
            else:
                logging.info(f"{part_name} is empty, filled with 0")
                fill_img(f, part_conf['size'])
            part_no += 1

        f.close()

        if mcu_part_conf:
            for mcu_conf in mcu_part_conf:
                self.gen_falsh_disk_mul(medium, disk_img, mcu_conf)

        # self.alignment(medium)
        logging.info(f"{disk_img} make success")

        # make flash_disk_nose.img
        if os.path.isfile(self.fpt_nose_img) and medium == "nor":
            f_nose = open(self.nor_nose_img, 'wb')
            with open(self.fpt_nose_img, 'rb') as ff:
                f_nose.write(ff.read())

            disk_nose_img = self.nor_nose_img
            part_no = 1
            mcu_nonsec_part_conf = []
            for part_name, part_conf in disk_conf.items():
                if part_conf['raw_img_list'] and not mcu_nonsec_part_conf:
                    mcu_nonsec_part_conf = part_conf
                if part_no != part_conf['part_num']:
                    logging.error("{}: part number error".format(part_name))
                    sys.exit(1)

                sub_name = part_conf['base_name'] + "_nose.img" \
                    if part_conf['nose_support'] \
                    else part_conf['base_name'] + ".img"
                sub_img = g_env.image_out_dir + "/" + sub_name

                f_nose.seek(part_conf['start'])
                if os.path.isfile(sub_img):
                    sub_img_size = os.path.getsize(sub_img)
                    if sub_img_size > part_conf['size']:
                        logging.error("{} size {} is larger then part size \
                                      {}".format(sub_img, sub_img_size,
                                      part_conf['size']))
                        sys.exit(-1)
                    logging.info(f"{sub_name} is filled to \
                        {os.path.basename(disk_nose_img)}".replace("    ", ""))
                    with open(sub_img, 'rb') as ff:
                        while True:
                            buf = ff.read(MAX_BUFFER_100M)
                            if buf:
                                f_nose.write(buf)
                            else:
                                break
                else:
                    logging.info(f"{part_name} is empty, filled with 0")
                    fill_img(f_nose, part_conf['size'])
                part_no += 1
            f_nose.close()

            if mcu_nonsec_part_conf:
                self.gen_falsh_disk_mul(medium,
                                        disk_nose_img,
                                        mcu_nonsec_part_conf,
                                        "_nonsec")
            # self.alignment(medium + "_nose")
            logging.info(f"{disk_nose_img} make success")

        self.done_task += 1

    def make_img(self, part):
        """
        @description: Make an image according to the input parameters
        ---------
        @param: None
        -------
        @Returns: None
        -------
        """
        if part == "disk":
            total_task = 2 + \
                len(list(self.conf_d['nor'].keys())) + \
                len(list(self.conf_d['emmc'].keys())) + 3
            if self.recovery_en == "y":
                total_task += len(list(self.recovery_conf_d['nor'].keys())) +\
                           len(list(self.recovery_conf_d['emmc'].keys())) + 3

            self.init_bar(total_task)
            self.prepare_gpt(self.conf_d, self.recovery_conf_d)
            self.prepare_img(self.conf_d)
            self.prepare_img(self.recovery_conf_d, "nor")
            self.prepare_img(self.recovery_conf_d, "emmc")
            self.make_disk_img(self.recovery_conf_d['nor'], "nor_recovery")
            self.make_disk_img(self.recovery_conf_d['emmc'], "emmc_recovery")
            self.make_disk_img(self.recovery_conf_d['emmc'], "ufs_recovery")
            self.make_disk_img(self.conf_d['nor'], "nor")
            self.make_disk_img(self.conf_d['emmc'], "emmc")
            self.make_disk_img(self.conf_d['emmc'], "ufs")
        elif part == "all":
            total_task = 2 + len(list(self.conf_d['nor'].keys())) + \
                         len(list(self.conf_d['emmc'].keys())) + 1
            if self.recovery_en == "y":
                total_task += len(list(self.recovery_conf_d['nor'].keys())) + 1
            self.init_bar(total_task)
            self.prepare_gpt(self.conf_d, self.recovery_conf_d)
            self.prepare_img(self.conf_d)
            self.prepare_img(self.recovery_conf_d, "nor")
            self.make_disk_img(self.recovery_conf_d['nor'], "nor_recovery")
            self.make_disk_img(self.conf_d['nor'], "nor")
        elif part == "flash_disk":
            total_task = 2 + len(list(self.conf_d['nor'].keys())) + 1
            if self.recovery_en == "y":
                total_task += len(list(self.recovery_conf_d['nor'].keys())) + 1
            self.init_bar(total_task)
            self.prepare_gpt(self.conf_d, self.recovery_conf_d)
            self.prepare_img(self.conf_d, "nor")
            self.prepare_img(self.recovery_conf_d, "nor")
            self.make_disk_img(self.recovery_conf_d['nor'], "nor_recovery")
            self.make_disk_img(self.conf_d['nor'], "nor")
        elif part == "recovery":
            if self.recovery_en != "y":
                return
            total_task = 2 + len(list(self.conf_d['nor'].keys())) + \
                         len(list(self.recovery_conf_d['nor'].keys())) + \
                         len(list(self.recovery_conf_d['emmc'].keys())) + 3
            self.init_bar(total_task)
            self.prepare_gpt(self.conf_d, self.recovery_conf_d)
            self.prepare_img(self.conf_d, "nor")

            self.prepare_img(self.recovery_conf_d, "nor")
            self.prepare_img(self.recovery_conf_d, "emmc")
            self.make_disk_img(self.recovery_conf_d['nor'], "nor_recovery")
            self.make_disk_img(self.recovery_conf_d['emmc'], "emmc_recovery")
            self.make_disk_img(self.recovery_conf_d['emmc'], "ufs_recovery")
        elif part == "emmc_disk":
            self.init_bar(1)
            self.make_disk_img(self.conf_d['emmc'], "emmc")
        elif part == "ufs_disk":
            self.init_bar(1)
            self.make_disk_img(self.conf_d['emmc'], "ufs")
        elif part == "gpt":
            self.init_bar(2)
            self.prepare_gpt(self.conf_d, self.recovery_conf_d)
        elif part in self.conf_d['nor']:
            total_task = 1
            self.init_bar(total_task)
            self.gen_img(part, self.conf_d['nor'][part], self.conf_d['global'])
        elif part in self.conf_d['emmc']:
            self.init_bar(1)
            self.gen_img(part, self.conf_d['emmc']
                         [part], self.conf_d['global'])
        else:
            logging.error("parameter error, please re-enter")

        if self.done_task != self.total_task:
            raise Exception(f"package image failed;{self.done_task}:\
{self.total_task}")
        self.partition_post_cmd()
        self.bar.finish(True)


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
                prepare_img = Prepare_img(g_env.gpt_config,
                                          g_env.gpt_recovery_config)
                prepare_img.make_img(arg)
            except (BaseException, Exception) as e:
                logging.error(e)
                logging.error(e.__traceback__.tb_frame.f_globals["__file__"])
                logging.error(e.__traceback__.tb_lineno)
                prepare_img.bar.finish(False)
                if os.path.isfile(os.getenv('OUTPUT_LOG_DIR') +
                                  "/package.log"):
                    with open(os.getenv('OUTPUT_LOG_DIR') + "/package.log",
                              'r') as f:
                        print(f.read())
                sys.exit(-1)
        else:
            usage()
            sys.exit()


if __name__ == '__main__':
    logging.basicConfig(level=logging.INFO,
                        filename=os.getenv('OUTPUT_LOG_DIR') + "/package.log",
                        filemode="w",
                        format="%(asctime)s - %(filename)s - %(funcName)s \
                                - %(levelname)s - %(message)s"
                        .replace('    ', ''))
    main(sys.argv)
