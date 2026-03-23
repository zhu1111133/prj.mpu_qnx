//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <dirent.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <utime.h>
#include <errno.h>
#include <ctype.h>

// #define DEBUG
#ifdef DEBUG
#define printf_dbg(fmt, ...) printf("debug: " fmt, ##__VA_ARGS__)
#else
#define printf_dbg(fmt, ...) do {} while (0)
#endif

#define MAX_PATH 512
#define BUFFER_SIZE 4096

static void message_rotate(const char *dir, int number)
{
	int ret = 0;
	char old_path[MAX_PATH] = { 0 };
	char new_path[MAX_PATH] = { 0 };

	if (chdir(dir) != 0) {
		printf_dbg("no directory %s\n", dir);
		return;
	}

	for (int i = number; i > 0; i--) {
		// coverity[cert_err33_c_violation:SUPPRESS]
		snprintf(old_path, sizeof(old_path), "message.%d", i - 1);
		// coverity[cert_err33_c_violation:SUPPRESS]
		snprintf(new_path, sizeof(new_path), "message.%d", i);
		ret = rename(old_path, new_path);
		if (ret < 0 && errno != ENOENT) {
			printf("ERR: rotating log files error %d, %s to %s\n", ret, old_path, new_path);
		}
		printf_dbg("rotate %s to %s ret %d\n", old_path, new_path, ret);
	}
	ret = rename("message", "message.0");
	if (ret < 0 && errno != ENOENT) {
		printf("ERR: rotating log files error %d, message to message.0\n", ret);
	}
}

static int has_resetcount(const char *filename)
{
	char buffer[BUFFER_SIZE] = { 0 };
	off_t offset = 0;
	int found = 0;
	size_t read_size = 0;
	ssize_t bytes_read = 0;
	char *start = NULL;

	int fd = open(filename, O_RDONLY);
	if (fd < 0) {
		printf("no file %s\n", filename);
		return 0;
	}

	offset = lseek(fd, 0, SEEK_END);
	if (offset > 0) {
		read_size = offset > (off_t)BUFFER_SIZE ? (size_t)BUFFER_SIZE : (size_t)offset;
		offset -= (off_t)read_size;
		if (lseek(fd, offset, SEEK_SET) < 0) {
			printf("lseek %s break\n", filename);
			close(fd);
			return 0;
		}

		bytes_read = read(fd, buffer, read_size);
		if (bytes_read < 0) {
			printf("read %s break\n", filename);
			close(fd);
			return 0;
		}
		buffer[BUFFER_SIZE - 1] = (char)'\0';

		/* scan from end */
		for (ssize_t i = bytes_read - 2; i >= 0; i--) {
			if (buffer[i] == '\n') {
				start = &buffer[i + 1];
				if (strstr(start, "resetcount:") != NULL) {
					found = 1;
					close(fd);
					return found;
				}
				break;
			}
		}
	}

	/* scan from start */
	(void)lseek(fd, 0, SEEK_SET);
	bytes_read = read(fd, buffer, BUFFER_SIZE - 1);
	if (bytes_read > 0) {
		buffer[bytes_read] = '\0';
		if (strstr(buffer, "resetcount:") != NULL) {
			found = 1;
		}
	}

	close(fd);
	return found;
}

static void message_add_reset_count(const char *dir, const char *reset_count)
{
	struct dirent *entry = NULL;
	int ret = 0;
	int fd = -1;
	char filename[MAX_PATH] = { 0 };
	struct stat st = { 0 };
	char content[256] = { 0 };
	struct timespec times[2] = { 0 };
	size_t len = 0;

	if (chdir(dir) != 0) {
		printf_dbg("no directory %s\n", dir);
		return;
	}

	DIR *d = opendir(".");
	if (d == NULL) {
		printf_dbg("no directory %s\n", dir);
		return;
	}

	while ((entry = readdir(d)) != NULL) {
		if (strncmp(entry->d_name, "message.", 8) != 0)
			continue;

		// coverity[cert_err33_c_violation:SUPPRESS]
		snprintf(filename, sizeof(filename), "%s", entry->d_name);

		if (has_resetcount(filename) == 0) {
			ret = stat(filename, &st);
			if (ret != 0) {
				printf("get %s stat failed %d\n", filename, ret);
				continue;
			}

			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			fd = open(filename, O_WRONLY | O_APPEND);
			if (fd < 0) {
				printf("no file %s\n", filename);
				continue;
			}

			len = (size_t)snprintf(content, sizeof(content), "\nresetcount: %s\n", reset_count);
			if (write(fd, content, len) != (ssize_t)len) {
				printf("write %s failed %d\n", filename, ret);
			}
			close(fd);

			/* reserve file time */
			times[0].tv_sec = st.st_atim.tv_sec;
			times[0].tv_nsec = st.st_atim.tv_nsec;
			times[1].tv_sec = st.st_mtim.tv_sec;
			times[1].tv_nsec = st.st_mtim.tv_nsec;
			if (utimensat(AT_FDCWD, filename, times, 0) != 0)
				printf("reserve %s time failed\n", filename);
			printf_dbg("%s add resetcount %s\n", filename, reset_count);
		}
	}
	closedir(d);
}

static int find_oldest(const char *dir, const char *keyword, char *name)
{
	DIR *dp = NULL;
	struct dirent *e = NULL;
	char path[MAX_PATH] = { 0 };
	struct stat st = { 0 };
	struct timespec old = { 0 };
	int total_len = 0;

	dp = opendir(dir);
	if (dp == NULL) {
		printf_dbg("no directory %s\n", dir);
		return 0;
	}

	while ((e = readdir(dp)) != NULL) {
		if ((keyword != NULL && strstr(e->d_name, keyword) == NULL))
			continue;

#ifdef __linux__
		if (e->d_type != (uint8_t)DT_REG)
			continue;
#endif

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		total_len = (int)strlen(dir) + (int)strlen(e->d_name) + 2;
		if (total_len > MAX_PATH) {
			printf("path too long: %s/%s", dir, e->d_name);
			closedir(dp);
			return 0;
		}
		// coverity[cert_err33_c_violation:SUPPRESS]
		snprintf(path, sizeof(path), "%s/%s", dir, e->d_name);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (stat(path, &st) == 0 && S_ISREG(st.st_mode)) {
			struct timespec mtime = st.st_mtim;
			if (old.tv_sec == 0 || mtime.tv_sec < old.tv_sec ||
			    (mtime.tv_sec == old.tv_sec && mtime.tv_nsec < old.tv_nsec)) {
				old = mtime;
				strncpy(name, path, MAX_PATH);
			}
		}
	}
	name[MAX_PATH - 1] = '\0';
	printf_dbg("oldest %s\n", name);
	closedir(dp);
	return 1;
}

static int count_files(const char *dir, const char *keyword)
{
	DIR *dp = NULL;
	struct dirent *e = NULL;
	int cnt = 0;

	dp = opendir(dir);
	if (dp == NULL) {
		printf_dbg("no directory %s\n", dir);
		return 0;
	}

	while ((e = readdir(dp)) != NULL) {
#ifdef __linux__
		if (e->d_type == (uint8_t)DT_REG && (keyword == NULL || strstr(e->d_name, keyword) != NULL))
			cnt++;
#elif __QNX__
		char path[MAX_PATH] = { 0 };
		struct stat st = { 0 };
		// coverity[cert_err33_c_violation:SUPPRESS]
		snprintf(path, sizeof(path), "%s/%s", dir, e->d_name);
		if (stat(path, &st) == 0) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (S_ISREG(st.st_mode) && (keyword == NULL || strstr(e->d_name, keyword) != NULL))
				cnt++;
		}
#endif
	}
	closedir(dp);
	printf_dbg("count_files %d\n", cnt);
	return cnt;
}

static int dir_size(const char *dir)
{
	char path[MAX_PATH] = { 0 };
	struct stat st = { 0 };
	DIR *dp = NULL;
	struct dirent *e = NULL;
	int total = 0;
	int ret = 0;
	int total_len = 0;

	dp = opendir(dir);
	if (dp == NULL) {
		printf_dbg("no directory %s\n", dir);
		return 0;
	}

	while ((e = readdir(dp)) != NULL) {
#ifdef __linux__
		if (e->d_type != (uint8_t)DT_REG)
			continue;
#endif

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		total_len = (int)strlen(dir) + (int)strlen(e->d_name) + 2;
		if (total_len > MAX_PATH) {
			printf("path too long: %s/%s", dir, e->d_name);
			closedir(dp);
			return 0;
		}
		// coverity[cert_err33_c_violation:SUPPRESS]
		snprintf(path, sizeof(path), "%s/%s", dir, e->d_name);

		ret = stat(path, &st);
		if (ret != 0)
			continue;

#ifdef __QNX__
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (S_ISREG(st.st_mode) == 0)
			continue;
#endif

		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		total += st.st_blocks >> 1U;
	}
	closedir(dp);

	printf_dbg("%s size %d KB\n", dir, total);
	return total;
}

static void check(const char *dir, const char *keyword, int max, int is_size)
{
	char name[MAX_PATH] = { 0 };
	int condition = 0;
	int ret = 0;

	while (1) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		condition = is_size == 1 ? dir_size(dir) > max : count_files(dir, keyword) > max;
		if (condition == 0)
			break;

		*name = (char)0;
		ret = find_oldest(dir, is_size == 1 ? NULL : keyword, name);
		if (ret == 0 || (*name) == (char)0)
			break;

		unlink(name);
	}
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violatiion reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
int main(int argc, char *argv[])
{
	if (argc < 2) {
		printf("Usage: %s <command> [args]\n"
		       "  Commands:\n"
		       "    rotate <log_dir> <num_files>\n"
		       "    add_resetcount <log_dir> <reset_count>\n"
		       "    del_by_cnt <log_dir> <max_files>\n"
		       "    del_by_cnt_keyword <log_dir> <keyword> <max_files>\n"
		       "    del_by_size <log_dir> <max_size(KB)>\n"
			   "  Attentions:\n"
			   "    file path len must less than 512\n"
			   "    only check log_dir, not include subdirectory\n\n",
		       argv[0]);
		return 1;
	}

	if (strcmp(argv[1], "rotate") == 0 && argc == 4)
		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
		//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7.01
		message_rotate(argv[2], atoi(argv[3]));

	else if (strcmp(argv[1], "add_resetcount") == 0 && argc == 4)
		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
		//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7.01
		message_add_reset_count(argv[2], argv[3]);

	else if (strcmp(argv[1], "del_by_cnt") == 0 && argc == 4)
		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
		//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7.01
		check(argv[2], NULL, atoi(argv[3]), 0);

	else if (strcmp(argv[1], "del_by_cnt_keyword") == 0 && argc == 5)
		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
		//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7.01
		check(argv[2], argv[3], atoi(argv[4]), 0);

	else if (strcmp(argv[1], "del_by_size") == 0 && argc == 4)
		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
		//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7.01
		check(argv[2], NULL, atoi(argv[3]), 1);

	else {
		printf("Unknown command: %s\n", argv[1]);
		return 1;
	}

	return 0;
}
