#ifndef FILE_PROC_H
#define FILE_PROC_H

#include <stdint.h>

#define FILE_PROC_SUCCESS (0)
#define FILE_PROC_FAILD (-1)

uint8_t* file_read_alloc(char *infile, uint32_t *bufsize);
void file_read_free(uint8_t *in);
int32_t file_write(char *flash_path, uint8_t* buf, uint32_t filesize);
int32_t file_copy(char *src_file_name, char* dst_file_name);

#endif