//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*
 *	  J6X veerpom mapping
 *
 *    COPYRIGHT NOTICE
 *    Copyright 2024 Horizon Robotics, Inc.
 *    All rights reserved.
 *
 *    qiang.wang@horizon.cc
 */
#include <stdio.h>
#include <dirent.h>
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <errno.h>
#include "veeprom.h"

// #define _DEBUG_

#ifdef _DEBUG_
#define DEBUG(format,...) printf("FILE: " __FILE__ ", LINE: %d: " format , __LINE__, ##__VA_ARGS__)
#else
#define DEBUG(format,...)
#endif

//#define DEBUG
#define WARN
#define ERROR   printf

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define _STRINGIFY(s) #s

#define SECTOR_SIZE_MMC (512)
#define SECTOR_SIZE_UFS (2048)

#define BUFFER_SIZE 2048
#define VEEPROM_LOG "/tmp/veeprom_log.txt"

static char veeprom_log[256] = {'\0'};

static char *veeprom_dev = "/dev/block/platform/by-name/veeprom";
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static char *partition_sel = "veeprom";
static unsigned int start_sector;
static unsigned int end_sector;
static unsigned int blk_sector_size;
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int fd = -1;
static char buffer[BUFFER_SIZE];
#define alignment_up(a, size)	((a+size-1) & (~ (size-1)))
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static int32_t bootmode;

void set_partition_sel(char* partition)
{
    partition_sel = partition;
}

static int get_boot_mode(void)
{
	int ret = 0;
	int fd_bootmode;
	char bootdevice_name[32] = {0};

	fd_bootmode=open("/sys/class/boardinfo/bootdevice_name", O_RDONLY);
    if (fd_bootmode < 0) {
        ERROR("Error: open bootdevice_name fail\n");
        return  -1;
    }
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ret = read(fd_bootmode, bootdevice_name, sizeof(bootdevice_name));
	close(fd_bootmode);
	if (ret < 0)
		return -1;

	if(strcmp("mmc0", bootdevice_name) == 0) {
		blk_sector_size = SECTOR_SIZE_MMC;
		return PIN_2ND_EMMC;
	}
	else if(strcmp("scsi0", bootdevice_name) == 0) {
		blk_sector_size = SECTOR_SIZE_UFS;
		return PIN_2ND_UFS;
	}
	else {
		blk_sector_size = SECTOR_SIZE_MMC;
		return PIN_2ND_EMMC;
	}
}

static int is_parameter_valid(int offset, int size)
{
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    unsigned int max_size = (end_sector - start_sector + 1u) * blk_sector_size;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (offset + size > max_size)
        return 0;

    return 1;
}

// write log into /tmp/veeprom_log.txt
static int veeprom_write_log(const char *log)
{

	FILE *veeprom_file = fopen(VEEPROM_LOG, "a+");
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    if (!veeprom_file) return -1;
	fprintf(veeprom_file, "%s", log);
	fclose(veeprom_file);

    memset(veeprom_log, 0, sizeof(veeprom_log));
    return 0;
}

static int get_startend_sector(void)
{
	ssize_t len;
	int fd_veeprom_start, fd_veeprom_size;
	char veeprom_target[128] = {0};
	char veeprom_start_path[128] = {0};
	char veeprom_size_path[128] = {0};
	char *veeprom_raw;
	char start_sector_s[64] = {0};
	char size_sector_s[64] = {0};
	int size_sector;

	len = readlink(veeprom_dev, veeprom_target, sizeof(veeprom_target));
    if (len < 0) {
        perror("get_startend_sector readlink failed\n");
        return 1;
    }
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	veeprom_raw = strrchr(veeprom_target, '/');
	if (veeprom_raw != NULL) {
        veeprom_raw++; // 移动到子字符串的起始位置
    } else {
        printf("get_startend_sector: could not found a veeprom_target device\n");
		return -1;
    }
	snprintf(veeprom_start_path, sizeof(veeprom_start_path), "/sys/class/block/%s/start", veeprom_raw);
	snprintf(veeprom_size_path, sizeof(veeprom_size_path), "/sys/class/block/%s/size", veeprom_raw);

	fd_veeprom_start=open(veeprom_start_path, O_RDONLY);
    if (fd_veeprom_start < 0) {
        ERROR("Error: open fd_veeprom_start fail\n");
        return  -1;
    }
	len = read(fd_veeprom_start, start_sector_s, sizeof(start_sector_s));
	close(fd_veeprom_start);
	if (len < 0)
		return -1;
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	start_sector = (int)strtol(start_sector_s, NULL, 0);

//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	fd_veeprom_size=open(veeprom_size_path, O_RDONLY);
    if (fd_veeprom_size < 0) {
        ERROR("Error: open fd_veeprom_size fail\n");
        return  -1;
    }
	len = read(fd_veeprom_size, size_sector_s, sizeof(size_sector_s));
	close(fd_veeprom_size);
	if (len < 0)
		return -1;
//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	size_sector = (int)strtol(size_sector_s, NULL, 0);

    end_sector = start_sector + (unsigned int)size_sector - 1u;


	return 0;
}

static int get_name_in_blk(void)
{
	int ret = 0;

	if (get_startend_sector() < 0) {
		ERROR("Error get start/end sector\n");
		veeprom_write_log("Error get start/end sector\n");
		ret = -1;
	}
    return ret;
}

int veeprom_init(void)
{
	int ret = 0;

	bootmode = get_boot_mode();
	ret = get_name_in_blk();
	if (ret < 0) {
		ret = -1;
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit_err;
	}
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    DEBUG("dev_path:%s, start_sector=%d, end_sector=%d\n", veeprom_dev, start_sector, end_sector);

//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    fd = open(veeprom_dev, O_RDWR | O_SYNC);
    if (fd < 0) {
        ERROR("Error: open %s fail\n", veeprom_dev);
        snprintf(veeprom_log, sizeof(veeprom_log), "Error: open %s fail\n", veeprom_dev);
        veeprom_write_log(veeprom_log);
        ret = -1;
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto exit_err;
    }
exit_err:
    return ret;
}

void veeprom_exit(void)
{
    sync();
    close(fd);
    fd = -1;
}

static int veeprom_emmc_read(int offset, char *buf, int size)
{
    unsigned int sector_left = 0u;
    unsigned int sector_right = 0u;
    unsigned int sector_count = 0u;
    unsigned int offset_inner = 0u;
    unsigned int remain_inner = 0u;
    unsigned int i = 0u;
    ssize_t size_read = 0;
	/* compute sector count */
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	sector_left = offset / blk_sector_size;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	sector_right = (offset + size - 1u) / blk_sector_size;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	sector_count = sector_right - sector_left + 1u;
	DEBUG("sector_left = %d\n", sector_left);
	DEBUG("sector_right = %d\n", sector_right);

	for (i = 0; i < sector_count; ++i) {
		int operate_count = 0;
		memset(buffer, 0, sizeof(buffer));

//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
		if (lseek(fd, (sector_left + i) * blk_sector_size, SEEK_SET) < 0) {
		  ERROR("Error: lseek sector %d fail\n", sector_left + i);
		  return -1;
		}
        size_read = read(fd, buffer, sizeof(buffer));
		if (size_read < 0) {
		  ERROR("Error: read sector %d fail\n", sector_left + i);
		  return -1;
		}

		/* sector number: sector_left + i */
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		offset_inner = offset - (sector_left + i) * blk_sector_size;
		remain_inner = blk_sector_size - offset_inner;
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		operate_count = (remain_inner >= size ? size : remain_inner);
		size -= operate_count;
		offset += operate_count;
		DEBUG("%s:offset_inner = %d\n", __FUNCTION__, offset_inner);
		DEBUG("%s:operate_count = %d\n", __FUNCTION__, operate_count);
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		memcpy(buf, buffer + offset_inner, operate_count);
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		buf += operate_count;
	}

	return 0;

}

int veeprom_read(int offset, char *buf, int size)
{
	int ret = 0;

    if (is_parameter_valid(offset, size) == 0) {
        ERROR("Error: parameters invalid\n");
        return -1;
    }

	ret = veeprom_emmc_read(offset, buf, size);

	if (ret < 0) {
		printf("Error in veeprom_read: offset:0x%x, size:0x%x\n", offset, size);
	}
    return ret;
}


static int veeprom_emmc_write(int offset, const char *buf, int size)
{
    unsigned int sector_left = 0u;
    unsigned int sector_right = 0u;
    unsigned int sector_count = 0u;
    unsigned int offset_inner = 0u;
    unsigned int remain_inner = 0u;
    unsigned int i = 0u;
    ssize_t size_read = 0;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    sector_left = offset / blk_sector_size;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    sector_right = (offset + size - 1u) / blk_sector_size;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    sector_count = sector_right - sector_left + 1u;
    for (i = 0; i < sector_count; ++i) {
        int operate_count = 0;
        memset(buffer, 0, sizeof(buffer));

//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
        if (lseek(fd, (sector_left + i) * blk_sector_size, SEEK_SET) < 0) {
            DEBUG("Error: lseek sector %d fail\n", sector_left + i);
            return -1;
        }
        size_read = read(fd, buffer, sizeof(buffer));
        if (size_read < 0) {
            DEBUG("Error: read sector %d fail\n", sector_left + i);
            return -1;
        }

//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        offset_inner = offset - (sector_left + i) * blk_sector_size;
        remain_inner = blk_sector_size - offset_inner;
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        operate_count = (remain_inner >= size ? size : remain_inner);
        size -= operate_count;
        offset += operate_count;
        DEBUG("%s:offset_inner = %d\n", __FUNCTION__, offset_inner);
        DEBUG("%s:operate_count = %d\n", __FUNCTION__, operate_count);
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        memcpy(buffer + offset_inner, buf, operate_count);
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        buf += operate_count;

//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
        if (lseek(fd, (sector_left + i) * blk_sector_size, SEEK_SET) < 0) {
            DEBUG("Error: lseek sector %d fail\n", sector_left + i);
            return -1;
        }

        if (write(fd, buffer, sizeof(buffer)) < 0) {
            DEBUG("Error: write sector %d fail\n", sector_left + i);
            return -1;
        }
    }
    return 0;
}

int veeprom_write(int offset, const char *buf, int size)
{
	int ret = 0;

    if (is_parameter_valid(offset, size) == 0) {
        ERROR("Error: parameters invalid\n");
        return -1;
    }

	ret = veeprom_emmc_write(offset, buf, size);

	if (ret < 0) {
		printf("Error in veeprom_write: offset:0x%x, size:0x%x\n", offset, size);
	}

	return ret;
}

