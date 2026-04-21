//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2023 Horizon Robotics Inc.
 *  All rights reserved.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>

#define DEFAULT_ROTATED_LOGS 4
#define DEFAULT_FILE_SIZE_KBYTES 16
#define MAX_FILE_SIZE_KBYTES 4194304
#define MAX_ROTATED_LOGS 10000
#define OUTPUT_FILENAME_LEN 240
#define ROTATED_FILENAME_LEN (OUTPUT_FILENAME_LEN + 16)
#define READ_LOG_LEN 65536
#define unlikely(x) __builtin_expect(!!(x), 0)

static int32_t g_out_fd = -1;
static int32_t g_in_fd = -1;
static int32_t g_out_fd_oflag = (int32_t)((uint32_t)O_WRONLY | (uint32_t)O_APPEND | (uint32_t)O_CREAT);
static const char *g_nodename = NULL;
static const char *g_output_filename = NULL;
static int32_t g_max_rotated_logs = 0;
static int64_t g_file_size_kbytes = 0;
static int64_t g_file_size_bytes = 0;

static void show_help(const char *cmd)
{
	printf("Usage: %s [options]\n", cmd);
	printf("options include:\n"
	       "  -f <filename>   Log to file, length is limited to %d. Default to stdout\n"
	       "  -r [<kbytes>]   Rotate log every kbytes, length is limited to %dKB. default 16. Requires -f\n"
	       "  -n <count>      Sets max number of rotated logs to count, limited to %d, default 4\n"
	       "  -b <buffer>     Request alternate device log buffer\n"
	       "  -s              Synchronous write file\n",
	       OUTPUT_FILENAME_LEN, MAX_FILE_SIZE_KBYTES, MAX_ROTATED_LOGS);
}

static void signal_handler(int32_t signum)
{
	if (signum == SIGTERM || signum == SIGINT) {
		close(g_in_fd);
		if (g_out_fd > 2) {
			fsync(g_out_fd);
			close(g_out_fd);
		}
#ifdef __linux__
		raise(SIGKILL);
#elif __QNX__
		//coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
		// coverity[cert_sig30_c_violation:SUPPRESS]
		exit(0);
#endif
	}
}

static inline int32_t check_value(int32_t argc, char **argv)
{
	uint64_t file_size_bytes_tmp = 0;

	if (g_nodename == NULL) {
		printf("ERR: device log buffer node is NULL\n");
		show_help(argv[0]);
		return -1;
	}

	if (g_file_size_kbytes == 0)
		g_file_size_kbytes = DEFAULT_FILE_SIZE_KBYTES;
	file_size_bytes_tmp = (uint64_t)g_file_size_kbytes << 10;
	g_file_size_bytes = (int64_t)file_size_bytes_tmp;

	if (g_max_rotated_logs == 0)
		g_max_rotated_logs = DEFAULT_ROTATED_LOGS;

	return 0;
}

static int32_t parse_args(int32_t argc, char **argv)
{
	int32_t opt = 0;

	if (argc == 1) {
		show_help(argv[0]);
		return -1;
	}

	for (;;) {
		opt = getopt(argc, argv, "f:r:n:b:s");
		if (opt < 0) {
			break;
		}

		switch ((char)opt) {
		case 'b':
			g_nodename = optarg;
			break;
		case 'f':
			/* redirect output to a file */
			g_output_filename = optarg;
			if (strlen(g_output_filename) > (uint32_t)OUTPUT_FILENAME_LEN) {
				printf("ERR: file name is too long\n");
				return -1;
			}
			break;
		case 'r':
			errno = 0;
			g_file_size_kbytes = strtoll(optarg, NULL, 10);
			if (errno != 0 || g_file_size_kbytes > MAX_FILE_SIZE_KBYTES) {
				printf("ERR: file size is too big, errno: %d\n", errno);
				return -1;
			}
			break;
		case 'n':
			errno = 0;
			g_max_rotated_logs = (int32_t)strtol(optarg, NULL, 10);
			if (errno != 0 || g_max_rotated_logs > MAX_ROTATED_LOGS) {
				printf("ERR: rotated count is too big, errno: %d\n", errno);
				return -1;
			}
			break;
		case 's':
			g_out_fd_oflag = (int32_t)((uint32_t)O_WRONLY | (uint32_t)O_SYNC |
						   (uint32_t)O_APPEND | (uint32_t)O_CREAT);
			break;
		default:
			show_help(argv[0]);
			return -1;
		}
	}

	return check_value(argc, argv);
}

static void init_signal(void)
{
	errno = 0;
	signal(SIGTERM, signal_handler);
	if (errno != 0)
		printf("ERR: signal SIGTERM error, errno: %d\n", errno);
	errno = 0;
	signal(SIGINT, signal_handler);
	if (errno != 0)
		printf("ERR: signal SIGINT error, errno: %d\n", errno);
}

static void get_file_size(int32_t fd, int64_t *size)
{
	struct stat statbuf;
	if (fstat(fd, &statbuf) < 0) {
		printf("ERR: fstat fd(%d) error\n", fd);
		*size = 0;
	}
	*size = statbuf.st_size;
}

static inline void dump_file(const char *filename, int32_t max_rotated, int64_t max_size, int64_t out_size)
{
	int32_t ret = 0;
	int32_t i = 0;
	char file0[ROTATED_FILENAME_LEN];
	char file1[ROTATED_FILENAME_LEN];

	/* dump file */
	if ((filename != NULL) && out_size >= max_size) {
		close(g_out_fd);
		g_out_fd = -1;
		for (i = max_rotated; i > 0; i--) {
			// coverity[cert_err33_c_violation:SUPPRESS]
			snprintf(file1, ROTATED_FILENAME_LEN, "%s.%d", filename, i);
			if (unlikely(i == 1)) {
				// coverity[cert_err33_c_violation:SUPPRESS]
				snprintf(file0, ROTATED_FILENAME_LEN, "%s", filename);
			} else {
				// coverity[cert_err33_c_violation:SUPPRESS]
				snprintf(file0, ROTATED_FILENAME_LEN, "%s.%d", filename, i - 1);
			}
			//printf("rename %s to %s \n", file0, file1);
			ret = rename(file0, file1);
			if (ret < 0 && errno != ENOENT) {
				printf("ERR: rotating log files error %d, %s to %s\n", ret, file0, file1);
			}
		}
	}
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violatiion reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
int32_t main(int32_t argc, char *argv[])
{
	int32_t ret = 0;
	char read_log[READ_LOG_LEN] = { 0 };
	char write_log[READ_LOG_LEN] = { 0 };
	int32_t read_count = 0;
	int32_t write_count = 0;
	int64_t out_byte_count = 0;
	int32_t i = 0;

	if (parse_args(argc, argv) < 0)
		return -1;

	init_signal();
#ifndef __QNX__
	g_in_fd = open(g_nodename, O_RDONLY);
	if (g_in_fd < 0) {
		printf("ERR: open %s error %d\n", g_nodename, g_in_fd);
		return g_in_fd;
	}
#endif

	if (g_output_filename == NULL) {
		g_out_fd = STDOUT_FILENO;
	} else {
		g_out_fd = open(g_output_filename, g_out_fd_oflag, (uint32_t)S_IRUSR | (uint32_t)S_IWUSR);
		if (g_out_fd < 0) {
			printf("ERR: couldn't open output file %s %d\n", g_output_filename, g_out_fd);
#ifndef __QNX__
			close(g_in_fd);
#endif
			return g_out_fd;
		}
		get_file_size(g_out_fd, &out_byte_count);
	}

	while (1) {
		usleep(40000);
		write_count = 0;

#ifdef __QNX__
		g_in_fd = open(g_nodename, O_RDONLY);
		if (g_in_fd < 0) {
			printf("INFO: open %s again\n", g_nodename);
			continue;
		}
#endif

		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		(void)lseek(g_in_fd, 0, SEEK_SET);
		read_count = (int32_t)read(g_in_fd, read_log, READ_LOG_LEN);
		if (read_count < 0) {
			printf("ERR: read log %d\n", read_count);
			close(g_out_fd);
			close(g_in_fd);
			return read_count;
		}
		for (i = 0; i < read_count; i++) {
			if (read_log[i] != '\0') {
				//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
				write_log[write_count++] = read_log[i];
			}
		}
		if (write_count == 0) {
#ifdef __QNX__
			close(g_in_fd);
#endif
			continue;
		}

		/* if the file does not exist, create the file */
		if ((g_output_filename != NULL) && (access(g_output_filename, F_OK) == -1)) {
			if (g_out_fd >= 0)
				close(g_out_fd);
			g_out_fd = open(g_output_filename, g_out_fd_oflag,
					(uint32_t)S_IRUSR | (uint32_t)S_IWUSR);
			if (g_out_fd < 0) {
				printf("ERR: couldn't open output file %s %d\n", g_output_filename, g_out_fd);
				close(g_in_fd);
				return g_out_fd;
			}
			out_byte_count = 0;
		}

		ret = (int32_t)write(g_out_fd, write_log, (uint64_t)write_count);
		if (ret < 0) {
			printf("ERR: output to %s %d\n", g_output_filename, ret);
			close(g_out_fd);
			close(g_in_fd);
			return ret;
		}
		out_byte_count += ret;
#ifdef __QNX__
		close(g_in_fd);
#endif
		dump_file(g_output_filename, g_max_rotated_logs, g_file_size_bytes, out_byte_count);
	}
}
