#include "file_utils.hpp"

void do_sys_command(const char *sys_command, char * const buf, size_t &buf_size)
{
    FILE *stream = nullptr;

    memset(buf, '\0', sizeof(buf_size));

    stream = popen(sys_command, "r");
    buf_size = fread(buf, sizeof(char), buf_size,  stream);

    pclose(stream);
}

int32_t read_packed_file(const char *filename, uint8_t *addr0, uint32_t y_size)
{
    FILE *Fd = NULL;
    uint32_t file_read_size = 0;

    if (filename == NULL || addr0 == NULL || y_size == 0) {
        printf("invalid parameter\n");
        return -1;
    }

    Fd = fopen(filename, "r");

    if (Fd == NULL) {
        printf("ERR(%s):open(%s) fail\n", __func__, filename);
        return -1;
    }

    file_read_size = fread(addr0, 1, y_size, Fd);
    if (file_read_size != y_size) {
        fclose(Fd);
        printf("read bin(%s) to addr fail, file_read_size: %d, y_size: %d #1\n",
            filename, file_read_size, y_size);
        return -1;
    }

    fflush(Fd);

    if (Fd)
        fclose(Fd);

    return 0;
}

int32_t read_yuv420sp_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint32_t y_size)
{
    FILE *Fd = NULL;

    if (filename == NULL || addr0 == NULL || y_size == 0) {
        printf("ERR(%s):null param.\n", __func__);
        return -1;
    }

    Fd = fopen(filename, "r");

    if (Fd == NULL) {
        printf("ERR(%s):open(%s) fail\n", __func__, filename);
        return -1;
    }

    if (fread(addr0, 1, y_size, Fd) != y_size) {
        fclose(Fd);
        printf("read bin(%s) to addr fail #1\n", filename);
        return -1;
    }

    if (fread(addr1, 1, y_size / 2, Fd) != y_size / 2) {
        fclose(Fd);
        printf("read bin(%s) to addr fail #2\n", filename);
        return -1;
    }

    fflush(Fd);

    if (Fd)
        fclose(Fd);

    return 0;
}

int32_t disp_save_file(const char* filename, uint8_t** buf, uint64_t *size, uint32_t plane_num)
{
    FILE *fp = NULL;
    size_t written;
    uint32_t i;

    fp = fopen(filename, "wb");
    if (fp == NULL)
    {
        printf("open(%s) fail", filename);
        return -1;
    }

    for (i = 0; i < plane_num; i++)
    {
        written = fwrite(buf[i], 1, size[i], fp);
        if (written != size[i])
        {
            printf("Failed to write buf[%d] to file %s, written = %ld, size = %ld", i, filename, written, size[i]);
            fclose(fp);
            return -1;
        }
    }

    fflush(fp);
    fclose(fp);
    printf("Dumpfile(%s) successed\n", filename);
    return 0;
}

int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		printf("open(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size + size1);

	if (buffer == NULL) {
		printf("ERR:malloc file");
		fclose(yuvFd);
		return -1;
	}

	memcpy(buffer, srcBuf, size);
	memcpy(buffer + size, srcBuf1, size1);

	fflush(stdout);
	fwrite(buffer, 1, size + size1, yuvFd);
	fflush(yuvFd);

	if (yuvFd)
		fclose(yuvFd);
	if (buffer)
		free(buffer);

	return 0;
}

int dumpToFile(char *filename, char *srcBuf, unsigned int size)
{
	FILE *yuvFd = NULL;
	char *buffer = NULL;

	yuvFd = fopen(filename, "w+");

	if (yuvFd == NULL) {
		printf("ERRopen(%s) fail", filename);
		return -1;
	}

	buffer = (char *)malloc(size);

	if (buffer == NULL) {
		printf(":malloc file");
		fclose(yuvFd);
		return -1;
	}

	memcpy(buffer, srcBuf, size);

	fflush(stdout);

	fwrite(buffer, 1, size, yuvFd);

	fflush(yuvFd);

	if (yuvFd)
		fclose(yuvFd);
	if (buffer)
		free(buffer);

	printf("filedump(%s, size(%d) is successed\n", filename, size);

	return 0;
}