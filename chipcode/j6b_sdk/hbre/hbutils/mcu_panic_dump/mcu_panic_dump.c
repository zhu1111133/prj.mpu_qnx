//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/* capture mcu crash sram and register info, which can be used
 *    restored and analyzed in laudbach trace 32
 */
#include <stdio.h>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <signal.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <pthread.h>


#define MAP_SIZE (0x2000000)
#define MAP_MASK (MAP_SIZE - 1)
#define THREAD_COUNT (8)
#define REGISTER_SIZE (23)
#define STACK_SIZE (0x600000)
#define REGNAME_WIDTH (10)
#ifdef MCU_PANIC_DUMP_DEBUG
#define DEBUG_PRINTF(fmt, ...)      \
	do {                            \
		printf(fmt, ##__VA_ARGS__); \
	} while (0)
#else
#define DEBUG_PRINTF(fmt, ...) \
	do {                       \
	} while (0)
#endif

typedef struct {
	void *map_base;
	off_t start_addr;
	size_t size;
	uint32_t *data;
} ThreadArgs;

char g_regs_name[][REGNAME_WIDTH] = {
	"R0",	"R1",  "R2",  "R3",	 "R4",	    "R5",	 "R6",	   "R7",
	"R8",	"R9",  "R10", "R11",	 "R12",	    "R13",	 "R14",	   "PC",
	"XPSR", "MSP", "PSP", "BASEPRI", "CONTROL", "FAULTMASK", "PRIMASK"
};

void *read_memory(void *args)
{
	ThreadArgs *thread_args = (ThreadArgs *)args;
	off_t start_addr = thread_args->start_addr;
	size_t size = thread_args->size;
	void *map_base = thread_args->map_base;
	uint32_t *data = thread_args->data;

	for (size_t i = 0; i < size; i++) {
		void *virt_addr = map_base + ((start_addr + 4 * i) & MAP_MASK);
		data[i] = *((uint32_t *)virt_addr);
	}

	pthread_exit(NULL);
}

void sigint_handler(int signum)
{
	(void)signum;
	exit(1);
}

void usage()
{
	;
}

void fd_print_word(FILE *fd, uint32_t addr, uint32_t value)
{
	fprintf(fd, "Data.Set SD:0x%08x  %%Long 0x%08x\n", addr, value);
}

void fd_print_reg(FILE *fd, uint32_t value, char *reg_name)
{
	// echo "Register.Set BASEPRI $rvalue" >> $cmmfile
	fprintf(fd, "Register.Set %-10s 0x%08x\n", reg_name, value);
}

void start_read_threads(FILE *fd, off_t start_addr, size_t size, int is_reg)
{
	int mem_fd;
	void *map_base;
	uint32_t addr;
	uint32_t value;
	uint32_t reg_name_idx;
	DEBUG_PRINTF("physical addr 0x%lx, size: 0x%lx\n", start_addr, size);

	if ((mem_fd = open("/dev/mem", O_RDWR | O_SYNC)) == -1) {
		perror("open");
		exit(1);
	}

    /* 4K page aligned */
	map_base = mmap(NULL, MAP_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED,
			mem_fd, start_addr & ~MAP_MASK);
	if (map_base == MAP_FAILED) {
		perror("mmap");
		close(mem_fd);
		exit(1);
	}

	pthread_t threads[THREAD_COUNT];
	ThreadArgs thread_args[THREAD_COUNT];
	size_t chunk_size = size / THREAD_COUNT;

	/* create multi read thread */
	for (int i = 0; i < THREAD_COUNT; ++i) {
		thread_args[i].map_base = map_base;
		thread_args[i].start_addr = i * chunk_size * 4;
		if (i != THREAD_COUNT - 1)
			thread_args[i].size = chunk_size;
		else
			thread_args[i].size =
				size - (chunk_size) * (THREAD_COUNT - 1);
		thread_args[i].data = (uint32_t *)malloc(thread_args[i].size *
							 sizeof(uint32_t));
		if (thread_args[i].data == NULL) {
			perror("malloc");
			munmap(map_base, MAP_SIZE);
			close(mem_fd);
			exit(1);
		}

		pthread_create(&threads[i], NULL, read_memory,
			       (void *)&thread_args[i]);
	}

	/* wait untile all threads ends*/
	for (int i = 0; i < THREAD_COUNT; ++i) {
		pthread_join(threads[i], NULL);
	}

	/* output to fd */
	for (int i = 0; i < THREAD_COUNT; ++i) {
		for (uint32_t j = 0; j < thread_args[i].size; j++) {
			addr = start_addr + thread_args[i].start_addr + j * 4;
			value = thread_args[i].data[j];
			if (!is_reg)
				fd_print_word(fd, addr, value);
			else {
				reg_name_idx = i * chunk_size + j;
				printf("reg_name_idx: %d, reg_name: %s\n",
				       reg_name_idx, g_regs_name[reg_name_idx]);
				fd_print_reg(fd, value,
					     g_regs_name[reg_name_idx]);
			}
		}
	}

	for (int i = 0; i < THREAD_COUNT; ++i) {
		if (thread_args[i].data != NULL)
			free(thread_args[i].data);
	}

	if (munmap(map_base, MAP_SIZE) == -1) {
		perror("munmap");
		close(mem_fd);
		exit(1);
	}
	close(mem_fd);
}

void print_cmm_header(FILE *fd)
{
	fprintf(fd, "SYStem.CPU HORIXON-R52\n");
	fprintf(fd, "SYStem.Option.DisMode ACCESS\n");
	fprintf(fd, "SYStem.Mode Attach\n");
	fprintf(fd, "List.auto\n");
	fprintf(fd, "Frame.view\n");
}

void print_cmm_end(FILE *fd)
{
	fprintf(fd, "d.load *.elf /nocode\n");
}

int main(int argc, char *argv[])
{
	FILE *fd;
	if (argc != 4) {
		printf("Usage: %s <hb_crash_register_dump> <hb_crash_stack_dump> <filename:e.g. r52.cmm>\n",
		       argv[0]);
		return -1;
	}
	signal(SIGINT, sigint_handler);

	uint64_t regs_addr = strtoul(argv[1], NULL, 16);
	uint64_t stack_addr = strtoul(argv[2], NULL, 16);
	char *str = argv[3];

	if (regs_addr % 4 || stack_addr % 4) {
		printf("used 4 aligned addr\n");
		exit(1);
	}

	fd = fopen(str, "w");
	if (fd == NULL) {
		printf("%s open failed\n", str);
		exit(1);
	}
	print_cmm_header(fd);
	fflush(fd);

	printf("hb_crash_register_dump: %08lX\n", regs_addr);
	printf("hb_crash_stack_dump: %08lX\n", stack_addr);
	printf("File to save: %s\n", str);

	printf("begin to dump stack\n");
	start_read_threads(fd, stack_addr, STACK_SIZE, 0);
	printf("end dumping stack\n");

	printf("begin to dump regs\n");
	start_read_threads(fd, regs_addr, REGISTER_SIZE, 1);
	printf("end dumping regs\n");

	fclose(fd);

	return 0;
}
