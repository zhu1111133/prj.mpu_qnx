#include <stdint.h>
#include <unistd.h>
#include <string.h>
#include <string>
#include <string_view>
#include <thread>

void do_sys_command(const char *sys_command, char * const buf, size_t &buf_size);

int32_t read_packed_file(const char *filename, uint8_t *addr0, uint32_t y_size);

int32_t read_yuv420sp_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint32_t y_size);

int32_t disp_save_file(const char* filename, uint8_t** buf, uint64_t *size, uint32_t plane_num);

int dumpToFile2plane(char *filename, char *srcBuf, char *srcBuf1, unsigned int size, unsigned int size1);

int dumpToFile(char *filename, char *srcBuf, unsigned int size);