#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file_proc.h"

#define MAX_FILE_SZ (2 * 1024 * 1024) //2M
#define BUFFER_SIZE (1024)

uint8_t* file_read_alloc(char *infile, uint32_t *bufsize)
{
	FILE *file;
	uint8_t *buffer;
	long file_size;

	file = fopen(infile, "r");
	if (file == NULL) {
		printf("file open failed, file %s\n", infile);
		return NULL;
	}

	fseek(file, 0, SEEK_END);
	file_size = ftell(file);
	rewind(file);

	if(file_size > MAX_FILE_SZ) {
		printf("file is larger than 2M, file size 0x%lx\n", file_size);
		return NULL;
	}

	buffer = (uint8_t*)malloc(file_size);
	if (buffer == NULL) {
		printf("malloc failed\n");
		fclose(file);
		return NULL;
	}

	if (fread(buffer, 1, file_size, file) != file_size) {
		printf("read file failed\n");
		free(buffer);
		fclose(file);
		return NULL;
	}

	fclose(file);
	*bufsize = file_size;
	return buffer;
}

void file_read_free(uint8_t *in)
{
	if(in != NULL) {
		free(in);
	}
}

int32_t file_write(char *path, uint8_t* buf, uint32_t filesize)
{
	FILE *file;
	file = fopen(path, "wb+");
	if (file == NULL) {
		printf("file open failed, file %s\n", path);
		return FILE_PROC_FAILD;
	}
	if (fwrite(buf, 1, filesize, file) != filesize) {
		printf("write file failed\n");
		fclose(file);
		return FILE_PROC_FAILD;
	}
	fclose(file);

	return FILE_PROC_SUCCESS;
}

int32_t file_copy(char *src_file_name, char* dst_file_name)
{
	FILE *src_file, *dst_file;
	char buffer[BUFFER_SIZE];
	size_t read_bytes, write_bytes;

	src_file = fopen(src_file_name, "rb");
	if (src_file == NULL) {
		printf("open src file failed, file %s\n", src_file_name);
		return FILE_PROC_FAILD;
	}

	dst_file = fopen(dst_file_name, "wb");
	if (dst_file == NULL) {
		printf("open dst file failed, file %s\n", dst_file_name);
		fclose(src_file);
		return FILE_PROC_FAILD;
	}

	while ((read_bytes = fread(buffer, 1, BUFFER_SIZE, src_file)) > 0) {
		write_bytes = fwrite(buffer, 1, read_bytes, dst_file);
		if (write_bytes != read_bytes) {
			printf("write to dst file failed\n");
			fclose(src_file);
			fclose(dst_file);
			return FILE_PROC_FAILD;
		}
	}

	fclose(src_file);
	fclose(dst_file);
	return FILE_PROC_SUCCESS;
}
