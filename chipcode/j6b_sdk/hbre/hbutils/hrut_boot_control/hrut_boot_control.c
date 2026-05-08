//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/**
 * A boot control tool for hobot
 *
 *	qiang.wang@horzion.auto
 *
 * COPYRIGHT NOTICE
 * Copyright 2025 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <fcntl.h>
#include <string.h>
#include <getopt.h>
#include <stdbool.h>
#include <stddef.h>
#include <unistd.h>

#include "hrut_boot_control.h"

#define MISC_PARTITION_NAME "misc" /**< misc partition name */
#define BYNAME_PATH "/dev/block/platform/by-name/" /**< by-name file path */
#define FLASHCMD_NODE "/dev/block/platform/by-name/flashcmd"
#define FLASHCMD_PATH "/usr/hobot/share/ota"
#define MISC_WRITE_CMD "misc_write_cmd"
#define AONREG_WRITE_CMD "aonreg_write_cmd"
#define OTAFLASH_MAGIC                (0x46434d44u)        /* magic FCMD */

#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#define SECTOR_SIZE (512U) /**< sector size */
#define ARRAY_2     (2U) /**< the max number of backup type partition */
#define ARRAY_256 	(256U)
#define ARRAY_128 	(128U)

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char	   g_short_options[] = "s:gdch";
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct option g_long_options[] = {
	{ "setpartition", required_argument, NULL, (int)'s' },
	{ "getpartition", no_argument, NULL, (int)'g' },
	{ "setdefault", no_argument, NULL, (int)'d' },
	{ "clearcount", no_argument, NULL, (int)'c' },
	{ "help", no_argument, NULL, (int)'h' },
	{ 0, 0, 0, (int)0 }
};

static void show_usage(char *process)
{
	printf("%s Usage:\n"
			"   -g, --getcurslot                   get current slot.\n"
			"   -s, --setcurslot [slot]            set slot.\n"
			"   -d, --set ab slot state to default.\n"
			"   -h, --help                         Display this help screen.\n",
	process);
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Check whether the AB boot control information structure is valid
 *
 * @param[in] ctrl: AB boot control information structure pointer
 *
 * @retval <0: failed
 * @retval =0: invalid
 * @retval =1: valid
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t is_bootctrl_valid(struct bootloader_control *ctrl)
{
	if (ctrl == NULL) {
		printf("Invalid input parameter, null ptr\n");
		return -1;
	}
	if (ctrl->magic == BOOT_CTRL_MAGIC) {
		return 1;
	} else {
		return 0;
	}
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief AB slot comparison to determine which to boot from
 *
 * @param[in] a: A slot information
 * @param[in] b: B slot information
 *
 * @retval >=0: B slot boot
 * @retval <0: A slot boot
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ab_compare_slots(const struct slot_metadata *a,
				const struct slot_metadata *b)
{
	/* Higher priority is better */
	if (a->priority != b->priority)
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		return (int32_t)(b->priority - a->priority);

	/* Higher successful_boot value is better, in case of same priority */
	if (a->successful_boot != b->successful_boot)
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		return (int32_t)(b->successful_boot - a->successful_boot);

	/* Higher tries_remaining is better to ensure round-robin */
	if (a->tries_remaining != b->tries_remaining)
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		return (int32_t)(b->tries_remaining - a->tries_remaining);

	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get current slot from misc
 *
 * @param[in] boot_ctrl: AB boot control information structure pointer
 *
 * @retval =0: A slot
 * @retval =1: B slot
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bootctrl_get_curslot_from_misc(struct bootloader_control *boot_ctrl)
{
	int32_t i, slot;

	if (is_bootctrl_valid(boot_ctrl) != 1) {
		printf("Invalid boot ctrl info\n");
		return -1;
	}

	if (boot_ctrl->nb_slot > ARRAY_SIZE(boot_ctrl->slot_info)) {
		printf("Invalid nb_slot %d, max %ld\n", boot_ctrl->nb_slot,
			   ARRAY_SIZE(boot_ctrl->slot_info));
		return -1;
	}

	slot = -1;
	for (i = 0; i < (int32_t)boot_ctrl->nb_slot; i++) {
		if ((uint8_t)0 != boot_ctrl->slot_info[i].verity_corrupted ||
		    (uint8_t)0 == boot_ctrl->slot_info[i].tries_remaining) {
			continue;
		}
		if (slot < 0 ||
		    ab_compare_slots(&boot_ctrl->slot_info[i],
				     &boot_ctrl->slot_info[slot]) < 0) {
			slot = i;
		}
	}
	printf("curslot read from misc is: %d\n", slot);
	return slot;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Calculate the CRC32 verify value
 *
 * @param[in] buf: Calculated data buffer
 * @param[in] size: size of buffer
 *
 * @retval >0: CRC verify value
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint32_t CRC32(const uint8_t *buf, size_t size)
{
    static uint32_t crc_table[256] = { 0 };
    uint32_t    ret = (uint32_t)-1; /* FIX change here */
    size_t      i;

    // Compute the CRC-32 table only once.
    if ((uint32_t)0 == crc_table[1]) {
        for (i = 0; i < 256U; ++i) {
            uint32_t crc = (uint32_t)i;
            for (uint32_t j = 0; j < 8U; ++j) {
                //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                uint32_t mask = -(crc & 1U);
                crc = (crc >> 1) ^ (0xEDB88320 & mask);
            }
            crc_table[i] = crc;
        }
    }
    for (i = 0; i < size; ++i) {
        ret = (ret >> 8) ^ crc_table[(ret ^ buf[i]) & 0xFFU];
    }

    return ~ret;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Send Flash command files
 *
 * @param[in] cmd: Command type to send
 *
 * @param[in] misc_data: misc data to write for misc write command
 *
 * @param[in] data_len: length of misc_data
 *
 * @param[in] offset: misc data offset in misc partition
 *
 * @retval =0: success
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t ota_write_flashcmd(const char *cmd, void *misc_data, uint32_t data_len, uint32_t offset)
{
	FILE	       *fpread = NULL;
	void	       *cmd_buf = NULL;
	fimage_update_t cmd_raw;
	uint64_t	cmd_bufsize;
	char		cmd_path[ARRAY_256] = { 0 };
	int		fd_write;

	if (cmd == NULL) {
		return -1;
	}

	snprintf(cmd_path, ARRAY_256, "%s/%s", FLASHCMD_PATH, cmd);

	if ((fpread = fopen(cmd_path, "r")) == NULL) {
		printf("open flashcmd: %s failed\n", cmd_path);
		return -1;
	}
	if (fread(&cmd_raw, sizeof(fimage_update_t), 1U, fpread) != 1UL) {
		printf("read cmd failed\n");
		fclose(fpread);
		return -1;
	}
	if (cmd_raw.magic != OTAFLASH_MAGIC) {
		printf("Invalid flash cmd magic: %x\n", cmd_raw.magic);
		fclose(fpread);
		return -1;
	}
	fclose(fpread);

	cmd_bufsize = sizeof(fimage_update_t);
	/* In misc write case, the buffer should includes the whole partition data */
	if ((strncmp(cmd, MISC_WRITE_CMD, sizeof(MISC_WRITE_CMD)) == 0)){
		cmd_bufsize += cmd_raw.partinfo.misc.length;
	}

	if (data_len + offset > cmd_raw.partinfo.misc.length) {
		printf("Misc data out of range\n");
		return -1;
	}

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	if ((cmd_buf = malloc(cmd_bufsize)) == NULL) {
		printf("malloc failed\n");
		return -1;
	}

	memcpy((void *__restrict)cmd_buf, (const void *__restrict)&cmd_raw, sizeof(fimage_update_t));

	if ((strncmp(cmd, MISC_WRITE_CMD, sizeof(MISC_WRITE_CMD)) == 0)){
		/* cmd_buf is filled by zero because it is from malloc */
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		memcpy((cmd_buf + sizeof(fimage_update_t) + offset), misc_data, data_len);
	}

	fd_write = open(FLASHCMD_NODE, O_WRONLY);
	if (fd_write < 0) {
		printf("open flashcmd node: %s failed\n", FLASHCMD_NODE);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(cmd_buf);
		return -1;
	}
	if (write(fd_write, cmd_buf, cmd_bufsize) < 0) {
		printf("write cmd failed\n");
		close(fd_write);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(cmd_buf);
		return -1;
	}
	close(fd_write);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(cmd_buf);
	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Save AB boot control information structure
 *
 * @param[in] ctrl: AB boot control information structure pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bootctrl_update_and_save(struct bootloader_control *ctrl)
{
	int32_t ret;
	unsigned long offset;

	if (ctrl == NULL) {
		printf("Invalid input parameter, null ptr");
		return -1;
	}

	ctrl->crc32_le = htole32(CRC32((const uint8_t *)ctrl, offsetof(struct bootloader_control, crc32_le)));

	offset = offsetof(struct bootloader_message_ab, slot_suffix);

	ret = ota_write_flashcmd(MISC_WRITE_CMD, (char *)ctrl, (uint32_t)sizeof(struct bootloader_control), (uint32_t)offset);
	if (ret < 0 ) {
		printf("misc write failed, ret %d\n", ret);
	}

	return ret;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set the slot to active state
 *
 * @param[in] slot: 0-A; 1-B
 * @param[in] boot_ctrl: AB boot control information structure pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bootctrl_set_active_boot_slot(int32_t slot, struct bootloader_control *boot_ctrl)
{
	int32_t	       i;
	const uint32_t active_priority = 15;
	const uint32_t active_tries = 3;

	if (is_bootctrl_valid(boot_ctrl) != 1) {
		printf("Invalid boot ctrl info\n");
		return -1;
	}

	if (slot > (int32_t)boot_ctrl->nb_slot) {
		printf("Invalid boot slot %d\n", slot);
		return -1;
	}

	for (i = 0; i < (int32_t)boot_ctrl->nb_slot; i++) {
		if (i != slot) {
			if (boot_ctrl->slot_info[i].priority >= active_priority)
				boot_ctrl->slot_info[i].priority =
					active_priority - 1U;
		}
	}

	boot_ctrl->slot_info[slot].priority = (uint8_t)active_priority;
	boot_ctrl->slot_info[slot].tries_remaining = (uint8_t)active_tries;

	boot_ctrl->slot_info[slot].verity_corrupted = 0;

	if (bootctrl_update_and_save(boot_ctrl) < 0) {
		printf("Boot ctrl save failed\n");
		return -1;
	}

	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Update AB boot control information structure as default status
 *
 * @param[in] abc: AB boot control information structure pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ab_control_default(struct bootloader_control *abc)
{
	int32_t			   i;
	const struct slot_metadata metadata = { .priority = 15,
						.tries_remaining = 7,
						.successful_boot = 0,
						.verity_corrupted = 0,
						.reserved = 0 };

	if (NULL == abc)
		return -1;

	memcpy(abc->slot_suffix, "a\0\0\0", 4);
	abc->magic = BOOT_CTRL_MAGIC;
	abc->version = BOOT_CTRL_VERSION;
	abc->nb_slot = ARRAY_2;
	memset(abc->reserved0, 0, sizeof(abc->reserved0));
	for (i = 0; i < (int32_t)abc->nb_slot; ++i)
		abc->slot_info[i] = metadata;

	memset(abc->reserved1, 0, sizeof(abc->reserved1));

	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set AB boot control information structure as default status to misc
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bootctrl_set_default()
{
	struct bootloader_control bt = { 0 };

	if (ab_control_default(&bt)) {
		printf("bootloader control set default failed\n");
		return -1;
	}
	if (bootctrl_update_and_save(&bt)) {
		printf("bootctrl_write failed\n");
		return -1;
	}
	printf("set bootctrl info to default success\n");

	return 0;
}

static int32_t ota_file_to_buf(ota_file_info_t *ori_file, char *buffer, uint64_t buf_len)
{
    FILE   *fd_r = NULL;
    int32_t ret = 0;

    if ((ori_file == NULL) || (buffer == NULL)) {
        printf("file info is null\n");
        return -1;
    }

    fd_r = fopen(ori_file->path, "rb");
    if (fd_r == NULL) {
        printf("open file:%s failed\n", ori_file->path);
        return -1;
    }

    if (fseek(fd_r, (long)ori_file->offset, SEEK_SET) < 0 ||
        fread(buffer, 1, buf_len, fd_r) != buf_len) {
        printf("read %s file error\n", ori_file->path);
        ret = -1;
    }

    fclose(fd_r);
    return ret;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get AB boot control information structure from misc
 *
 * @param[out] boot_ctrl: AB boot control information structure pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t bootctrl_get_info(struct bootloader_control *boot_ctrl)
{
	int32_t		ret;
	uint64_t offset;
	ota_file_info_t misc_info = { 0 };

	offset = offsetof(struct bootloader_message_ab, slot_suffix);
	snprintf(misc_info.path, ARRAY_128, "%s%s", BYNAME_PATH,
		MISC_PARTITION_NAME);

	misc_info.medium = OTA_NOR;
	misc_info.offset = offset;

	ret = ota_file_to_buf(&misc_info, (char *)boot_ctrl, sizeof(struct bootloader_control));
	if (ret < 0) {
		printf("misc data read failed, ret %d\n", ret);
		return ret;
	}

	if (is_bootctrl_valid(boot_ctrl) != 1) {
		printf("check bootctrl valid failed! ret %d\n", ret);
		return -1;
	}

	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the next boot slot
 *
 * @retval =0: A partition
 * @retval =1: B partition
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t ota_get_next_expected_slot()
{
	int32_t			  slot = 0;
	struct bootloader_control boot_ctrl = { 0 };

	if (bootctrl_get_info(&boot_ctrl)) {
		printf("get boot ctrl info failed!\n");
		return -1;
	}
	slot = bootctrl_get_curslot_from_misc(&boot_ctrl);
	if (slot < 0) {
		printf("get next expected slot error!\n");
		return -1;
	}
	printf("next expected slot is:%d\n", slot);
	;
	return slot;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set the next boot slot
 *
 * @param[in] slot: 0-A; 1-B
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t ota_set_next_expected_slot(int32_t slot)
{
	int32_t			  ret;
	struct bootloader_control boot_ctrl = { 0 };

	if (bootctrl_get_info(&boot_ctrl)) {
		printf("get boot ctrl info failed!\n");
		return -1;
	}
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	ret = bootctrl_set_active_boot_slot(slot, &boot_ctrl);
	if (ret < 0) {
		printf("set active boot slot to %d error!\n", slot);
		return -1;
	}

	printf("set slot:%d to next expected success!\n", slot);
	return 0;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static int32_t bootctrl_clear_aon_bootcount(void)
{
	if (ota_write_flashcmd(AONREG_WRITE_CMD, NULL, 0, 0) < 0) {
		printf("Write AONREG clear command failed\n");
		return -1;
	}
	return 0;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int main(int argc, char *argv[])
{
	int ret, slot = 0;
	int opt = 0;
	int32_t flag_get_cur_slot = 0, flag_set_cur_slot = 0, flag_set_default_slot=0;
	int32_t flag_clear_bootcount = 0;

	while ((opt = getopt_long(argc, argv, g_short_options, g_long_options, NULL)) != -1) {
		switch (opt) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			case 'c':
				flag_clear_bootcount = 1;
				break;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			case 'g':
				flag_get_cur_slot = 1;
				break;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			case 's':
				flag_set_cur_slot = 1;
			//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
				slot = atoi(optarg);
				break;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			case 'd':
				flag_set_default_slot = 1;
				break;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			case 'h':
				show_usage(argv[0]);
				return 0;
			default:
				show_usage(argv[0]);
				return 0;
		}
	}

	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if (flag_get_cur_slot) {
		ret = ota_get_next_expected_slot();
		if(ret < 0) {
			return -1;
		}
		printf("%d\n", ret);
	} else if (flag_set_cur_slot) {
		ret = ota_set_next_expected_slot(slot);
		if (ret < 0) {
			printf("%s set default boot ctrl info failed, ret %d\n", __func__, ret);
			return -1;
		}
	} else if (flag_set_default_slot) {
		ret = bootctrl_set_default();
		if (ret < 0) {
			printf("%s set default boot ctrl info failed, ret %d\n", __func__, ret);
			return -1;
		}
	} else if (flag_clear_bootcount) {
		ret = bootctrl_clear_aon_bootcount();
		if (ret < 0) {
			printf("%s clear aon bootcount failed, ret %d\n", __func__, ret);
			return -1;
		}
	}
	return 0;
}

