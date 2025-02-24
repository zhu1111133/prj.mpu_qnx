/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2021 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include "power_api_test.h"

#include <sys/stat.h>
#include <unistd.h>

#define DMC_DEVFREQ_BASE get_devfreq_base()
#define DEVFREQ_CURRENT_FREQ get_devfreq_node("cur_freq")
#define DEVFREQ_TARGET_FREQ get_devfreq_node("target_freq")
#define DEVFREQ_MIN_FREQ get_devfreq_node("min_freq")
#define DEVFREQ_MAX_FREQ get_devfreq_node("max_freq")
#define DEVFREQ_GOVERNOR get_devfreq_node("governor")

#define MAX_FREQPATH_LEN (256)
#define CPU_FREQ_DIR_FMT "/sys/devices/system/cpu/cpufreq/policy%d/"

#define ERROR(fmt, ...) fprintf(stderr, fmt, ##__VA_ARGS__)
#define die(fmt, ...)                                                             \
	{                                                                         \
		fprintf(stderr, "%s:%d " fmt, __func__, __LINE__, ##__VA_ARGS__); \
		exit(-1);                                                         \
	}

#define MAX_BUF_SIZE 128

static int is_file_exist(const char *path)
{
	return 0 == access(path, F_OK);
}

const char *get_devfreq_base(void)
{
	if (is_file_exist("/sys/devices/platform/dmc0/devfreq/dmc0/cur_freq")) {
		printf("return /sys/devices/platform/dmc0/devfreq/dmc0/;\n");
		return "/sys/devices/platform/dmc0/devfreq/dmc0/";
	}
	printf("return /sys/devices/platform/dmc0/devfreq/devfreq0/;\n");
	return "/sys/devices/platform/dmc0/devfreq/devfreq0/";
}

struct {
	const char *node;
	char *path;
} devfreq_path_tables[] = {
	{ "cur_freq", NULL },
	{ "target_freq", NULL },
	{ "min_freq", NULL },
	{ "max_freq", NULL },
	{ "governor", NULL },
};

const char *get_devfreq_node(const char *node)
{
	int r;
	size_t i;

	for (i = 0; i < sizeof(devfreq_path_tables) / sizeof(devfreq_path_tables[0]); i++) {
		if (strcmp(devfreq_path_tables[i].node, node) != 0) {
			continue;
		}
		if (devfreq_path_tables[i].path == NULL) {
			r = asprintf(&devfreq_path_tables[i].path, "%s%s", get_devfreq_base(), node);
			if (r < 0) {
				abort();
			}
		}
		return devfreq_path_tables[i].path;
	}

	return NULL;
}

int get_cpu_online_count(cpu_bpu_info_t *dev)
{
	int32_t count = 0;
	int32_t idx = 0;
	char name[MAX_FREQPATH_LEN];
	bool ret;

	do {
		snprintf(name, sizeof(name),
			 CPU_FREQ_DIR_FMT "scaling_available_frequencies", idx);
		ret = is_file_exist(name);
		if (ret) {
			dev->policy_list[count] = idx;
			count++;
		}
		idx++;
	} while (idx < NR_CPUS);

	return count;
}

POWER_ONLINE get_bpu_online(int bpu_id)
{
	FILE *file;
	char line[MAX_BUF_SIZE];
	char filename[100];
	sprintf(filename, "/sys/devices/system/bpu/bpu%d/power_enable", bpu_id);
	file = fopen(filename, "r");
	if (!file)
		die("Could not open %s\n", filename);
	if (!fgets(line, MAX_BUF_SIZE, file))
		die("Could not get %s contents\n", filename);
	fclose(file);
	if (strcmp(line, "0\n") == 0) {
		return OFFLINE;
	} else
		return ONLINE;
}

void set_bpu_online(int bpu_id, POWER_ONLINE type)
{
	char cmd[100];
	if (type == ONLINE)
		sprintf(cmd, "echo 1 > /sys/devices/system/bpu/bpu%d/power_enable", bpu_id);
	else
		sprintf(cmd, "echo 0 > /sys/devices/system/bpu/bpu%d/power_enable", bpu_id);
	system(cmd);
}

void set_cpu_governor(int cpu_id, char *mode)
{
	char cmd[100];
	sprintf(cmd, "echo %s > /sys/devices/system/cpu/cpufreq/policy%d/scaling_governor", mode, cpu_id);
	system(cmd);
}

void set_bpu_governor(int bpu_id, char *mode)
{
	char cmd[100];
	snprintf(cmd, sizeof(cmd),
		 "echo %s > /sys/devices/system/bpu/bpu%d/devfreq/devfreq%d/governor",
		 mode, bpu_id, bpu_id + 1); // unknown
	system(cmd);
}

int get_cpu_governor(int cpu_id, char *mode)
{
	FILE *file;
	char line[MAX_BUF_SIZE];
	char filename[100];
	sprintf(filename, "/sys/devices/system/cpu/cpufreq/policy%d/scaling_governor", cpu_id);
	file = fopen(filename, "r");
	if (!file)
		die("Could not open %s\n", filename);
	if (!fgets(line, MAX_BUF_SIZE, file))
		die("Could not get %s contents\n", filename);
	fclose(file);

	if (1 == sscanf(line, "%s\n", mode)) {
		return 0;
	}

	die("Unexpected input in file %s (%s).\n", filename, line);
	return -1;
}

int get_bpu_governor(int bpu_id, char *mode)
{
	FILE *file;
	char line[MAX_BUF_SIZE];
	char filename[100];
	snprintf(filename, sizeof(filename),
		 "/sys/devices/system/bpu/bpu%d/devfreq/devfreq%d/governor",
		 bpu_id, bpu_id + 1); // unknown
	file = fopen(filename, "r");
	if (!file)
		die("Could not open %s\n", filename);
	if (!fgets(line, MAX_BUF_SIZE, file))
		die("Could not get %s contents\n", filename);
	fclose(file);

	if (1 == sscanf(line, "%s\n", mode)) {
		return 0;
	}

	die("Unexpected input in file %s (%s).\n", filename, line);
	return -1;
}

int get_cpu_freq(int cpu_id, cpu_bpu_freq_t *freq)
{
	FILE *file;
	char line[MAX_BUF_SIZE];
	char filename_cur_freq[100];
	char filename_min_freq[100];
	char filename_max_freq[100];
	sprintf(filename_cur_freq, "/sys/devices/system/cpu/cpufreq/policy%d/cpuinfo_cur_freq", cpu_id);
	sprintf(filename_min_freq, "/sys/devices/system/cpu/cpufreq/policy%d/cpuinfo_min_freq", cpu_id);
	sprintf(filename_max_freq, "/sys/devices/system/cpu/cpufreq/policy%d/cpuinfo_max_freq", cpu_id);

	file = fopen(filename_cur_freq, "r");
	if (!file)
		die("Could not open %s\n", filename_cur_freq);
	if (!fgets(line, MAX_BUF_SIZE, file))
		die("Could not get %s contents\n", filename_cur_freq);
	fclose(file);
	sscanf(line, "%ld\n", &freq->cur_freq);

	file = fopen(filename_min_freq, "r");
	if (!file)
		die("Could not open %s\n", filename_min_freq);
	if (!fgets(line, MAX_BUF_SIZE, file))
		die("Could not get %s contents\n", filename_min_freq);
	fclose(file);
	sscanf(line, "%ld\n", &freq->min_freq);

	file = fopen(filename_max_freq, "r");
	if (!file)
		die("Could not open %s\n", filename_max_freq);
	if (!fgets(line, MAX_BUF_SIZE, file))
		die("Could not get %s contents\n", filename_max_freq);
	fclose(file);
	sscanf(line, "%ld\n", &freq->max_freq);

	return 0;
}

int get_bpu_freq(int bpu_id, cpu_bpu_freq_t *freq)
{
	FILE *file;
	char line[MAX_BUF_SIZE];
	char filename_cur_freq[100];
	char filename_min_freq[100];
	char filename_max_freq[100];

	//set_bpu_freq
	//echo 200000000 > /sys/devices/system/bpu/bpu0/devfreq/devfreq*/userspace/set_freq

	snprintf(filename_min_freq, sizeof(filename_min_freq),
		 "/sys/devices/system/bpu/bpu%d/devfreq/devfreq%d/min_freq", bpu_id, bpu_id + 1);
	snprintf(filename_max_freq, sizeof(filename_max_freq),
		 "/sys/devices/system/bpu/bpu%d/devfreq/devfreq%d/max_freq", bpu_id, bpu_id + 1);
	snprintf(filename_cur_freq, sizeof(filename_cur_freq),
		 "/sys/devices/system/bpu/bpu%d/devfreq/devfreq%d/cur_freq", bpu_id, bpu_id + 1);

	file = fopen(filename_cur_freq, "r");
	if (!file)
		die("Could not open %s\n", filename_cur_freq);
	if (!fgets(line, MAX_BUF_SIZE, file))
		die("Could not get %s contents\n", filename_cur_freq);
	fclose(file);
	sscanf(line, "%ld\n", &freq->cur_freq);

	file = fopen(filename_min_freq, "r");
	if (!file)
		die("Could not open %s\n", filename_min_freq);
	if (!fgets(line, MAX_BUF_SIZE, file))
		die("Could not get %s contents\n", filename_min_freq);
	fclose(file);
	sscanf(line, "%ld\n", &freq->min_freq);

	file = fopen(filename_max_freq, "r");
	if (!file)
		die("Could not open %s\n", filename_max_freq);
	if (!fgets(line, MAX_BUF_SIZE, file))
		die("Could not get %s contents\n", filename_max_freq);
	fclose(file);
	sscanf(line, "%ld\n", &freq->max_freq);

	return 0;
}

/*

/sys/devices/system/bpu/bpu1/devfreq/devfreq0/min_freq
/sys/devices/system/bpu/bpu1/devfreq/devfreq0/max_freq
/sys/devices/system/bpu/bpu1/devfreq/devfreq0/cur_freq
/sys/devices/system/bpu/bpu1/devfreq/devfreq1/min_freq
/sys/devices/system/bpu/bpu1/devfreq/devfreq1/max_freq
/sys/devices/system/bpu/bpu1/devfreq/devfreq1/cur_freq

*/

int get_ddr_freq(int ddr_id, ddr_freq_t *freq)
{
	FILE *file;
	char line[MAX_BUF_SIZE];

	freq->min_freq = 2666000;
	freq->max_freq = 4266000;

	file = fopen(DEVFREQ_TARGET_FREQ, "r");
	if (!file)
		die("Could not open %s\n", DEVFREQ_TARGET_FREQ);
	if (!fgets(line, MAX_BUF_SIZE, file))
		die("Could not get %s contents\n", DEVFREQ_TARGET_FREQ);
	fclose(file);
	sscanf(line, "%ld\n", &freq->cur_freq);

	return 0;
}

int get_ddr_freq_old(int ddr_id, ddr_freq_t *freq)
{
	FILE *file;
	char line[MAX_BUF_SIZE];
	char filename_min_freq[100];
	char filename_max_freq[100];

	sprintf(filename_min_freq, "/sys/devices/platform/dmc%d_min/min_freq", ddr_id);
	sprintf(filename_max_freq, "/sys/devices/platform/dmc%d_min/max_freq", ddr_id);

	file = fopen(filename_min_freq, "r");
	if (!file)
		die("Could not open %s\n", filename_min_freq);
	if (!fgets(line, MAX_BUF_SIZE, file))
		die("Could not get %s contents\n", filename_min_freq);
	fclose(file);
	sscanf(line, "%ld\n", &freq->min_freq);

	file = fopen(filename_max_freq, "r");
	if (!file)
		die("Could not open %s\n", filename_max_freq);
	if (!fgets(line, MAX_BUF_SIZE, file))
		die("Could not get %s contents\n", filename_max_freq);
	fclose(file);
	sscanf(line, "%ld\n", &freq->max_freq);

	file = fopen(DEVFREQ_TARGET_FREQ, "r");
	if (!file)
		die("Could not open %s\n", DEVFREQ_TARGET_FREQ);
	if (!fgets(line, MAX_BUF_SIZE, file))
		die("Could not get %s contents\n", DEVFREQ_TARGET_FREQ);
	fclose(file);
	sscanf(line, "%ld\n", &freq->cur_freq);

	return 0;
}

void run_debug()
{
	FILE *file;
	char line[MAX_BUF_SIZE];
	file = fopen(DEVFREQ_MAX_FREQ, "r");
	if (!file)
		die("Could not open %s\n", DEVFREQ_MAX_FREQ);
	if (!fgets(line, MAX_BUF_SIZE, file))
		die("Could not get %s contents\n", DEVFREQ_MAX_FREQ);
	fclose(file);

	printf("line %s \n", line);
}
void set_ddr_governor(int ddr_id, char *mode)
{
	char cmd[100];
	// sprintf(cmd,"echo %s > /sys/devices/platform/dmc%d/devfreq/devfreq%d/governor",mode,ddr_id,ddr_id);//unknown
	sprintf(cmd, "echo %s > %s ", mode, DEVFREQ_GOVERNOR); //unknown

	system(cmd);
}

int get_ddr_governor(int ddr_id, char *mode)
{
	FILE *file;
	char line[MAX_BUF_SIZE];
	file = fopen(DEVFREQ_GOVERNOR, "r");
	if (!file)
		die("Could not open %s\n", DEVFREQ_GOVERNOR);
	if (!fgets(line, MAX_BUF_SIZE, file))
		die("Could not get %s contents\n", DEVFREQ_GOVERNOR);
	fclose(file);

	if (1 == sscanf(line, "%s\n", mode)) {
		return 0;
	}

	die("Unexpected input in file %s (%s).\n", DEVFREQ_GOVERNOR, line);
	return -1;
}

int get_dev_info(cpu_bpu_info_t *dev)
{
	int i;
	dev->policy_count = get_cpu_online_count(dev);

	printf("live cpu cnt is %d \n", dev->policy_count);
	for (i = 0; i < dev->policy_count; i++) {
		get_cpu_freq(dev->policy_list[i], &dev->cpu_freq[i]);

		memset(dev->cpu_freq[i].governor, 0, 64);
		get_cpu_governor(dev->policy_list[i], dev->cpu_freq[i].governor);
	}

	//get_ddr_freq(0, &dev->ddr_freq);

	return 0;
}

void set_cpu_freq(int cpu_id, char *freq)
{
	char cmd[100];
	sprintf(cmd, "echo %s > /sys/devices/system/cpu/cpufreq/policy%d/scaling_setspeed", freq, cpu_id);
	system(cmd);
}

void set_default_freq()
{
	int i = 0;
	cpu_bpu_info_t dev;

	get_dev_info(&dev);
	//set gover to userspace
	for (i = 0; i < dev.policy_count; i++)
		set_cpu_governor(dev.policy_list[i], (char *)"userspace");

	//     //set freq to max
	for (i = 0; i < dev.policy_count; i++)
		set_cpu_freq(dev.policy_list[i], (char *)"2000000");

	//set gover to performance
	for (i = 0; i < dev.policy_count; i++)
		set_cpu_governor(dev.policy_list[i], (char *)"performance");
}
