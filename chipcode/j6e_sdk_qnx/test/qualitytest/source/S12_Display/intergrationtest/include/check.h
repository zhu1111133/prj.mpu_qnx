#ifndef CHECK_H_
#define CHECK_H_
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <pthread.h>
#include <errno.h>
#include <math.h>
#include <sys/stat.h>
#include <fcntl.h>

#ifdef __cplusplus
extern "C" {
#endif

int32_t disp_cal_md5(uint8_t** buf, uint64_t *size, uint32_t plane_num);
int32_t disp_check_md5(char *reasult, char *md5);
int32_t disp_compare_md5(char* res, char* golden);
int32_t disp_compare_md5_v2(char* res, char* golden_md5);
int32_t disp_compare_md5_v3(void *vaddr, size_t size, char *golden_md5);
int32_t disp_save_file(char* filename, uint8_t** buf, uint64_t *size, uint32_t plane_num);
int32_t disp_read_golden(char *reasult, char *md5, char *crc0, char *crc1);
#ifdef __cplusplus
}
#endif

#endif //CHECK_H_