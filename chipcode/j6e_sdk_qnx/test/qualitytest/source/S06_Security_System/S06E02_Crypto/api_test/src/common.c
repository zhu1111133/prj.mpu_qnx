#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <hb_st_key_manager.h>
#include <time.h>

int32_t get_random(void *buf, size_t len)
{
	int res = 0;
	int fd = -1;
	size_t read_len = 0;

	fd = open("/dev/urandom", O_RDONLY, 0);
	if (fd < 0) {
		printf("open /dev/urandom error\n");
		return -1;
	}

	read_len = read(fd, buf, len);
	if (read_len != len) {
		printf("read random error\n");
		res = -2;
	}

	close(fd);

	return res;
}

key_serial_t crypto_generate_key(uint32_t keytype, uint32_t key_bitlen)
{
	key_serial_t key_id;
	char key_description[32] = {0};
	char key_type_string[11]; // 10个字符的十六进制值 + 终止空字符 '\0'
	char payload[100];
	struct timespec spec;

	clock_gettime(CLOCK_MONOTONIC, &spec);
	time_t seconds = spec.tv_sec;
	long milliseconds = spec.tv_nsec;

    snprintf(key_description, 32, "%ld.%ld", seconds, milliseconds);

	sprintf(key_type_string, "0x%08X", keytype);
	key_type_string[10] = '\0';

    snprintf(payload, 100, "%s%d%s%s", "new ", key_bitlen, " keytype=", key_type_string);

	//Log_Error("payload:%s\n", payload);
	payload[99] = '\0';

	key_id = hb_st_key_add(NULL, key_description, payload, 99, 0);
	if (key_id < 0) {
		printf("%s %d: crypto_generate_key keyid 0x%lx fail\n", __func__, __LINE__, key_id);
		return -1;
	}

	printf("crypto generate key id %ld success\n", key_id);

	return key_id;
}

int crypto_invalidate_key(key_serial_t keyid)
{
	int64_t ret;

	ret = hb_st_key_invalidate(keyid);
	if (ret) {
		printf("%s %d: invalidate key id %ld fail\n", __func__, __LINE__, keyid);
	}

	printf("invalidate key id %ld success\n", keyid);

	return ret;
}

key_serial_t sm9_generate_tmp_key(key_serial_t masterkey_id, uint8_t *id, uint32_t id_len)
{
	key_serial_t eph_keyid;
    char sm9_kep_tmp_key_payload[100];
	char key_description[32] = {0};

	struct timespec spec;

	clock_gettime(CLOCK_MONOTONIC, &spec);
	time_t seconds = spec.tv_sec;
	long milliseconds = spec.tv_nsec;

    snprintf(key_description, 32, "%ld.%ld", seconds, milliseconds);

	memset(sm9_kep_tmp_key_payload, 0, sizeof(sm9_kep_tmp_key_payload));

    snprintf(sm9_kep_tmp_key_payload, 100, "%s%s0x%lx%s0x%lx%s0x%x", "new 256 keytype=0xA100004d",
    		" masterkeyid=", masterkey_id, " idaddr=", (int64_t)&id[0], " idsize=", id_len);
	sm9_kep_tmp_key_payload[99] = '\0';

	eph_keyid = hb_st_key_add(NULL, key_description, sm9_kep_tmp_key_payload, strlen(sm9_kep_tmp_key_payload), 0);
	
	if (eph_keyid < 0) {
		printf("%s %d: sm9 generate tmp keyid 0x%lx fail\n", __func__, __LINE__, eph_keyid);
		return -1;
	}

	printf("sm9 generate tmp key id %ld success\n", eph_keyid);

	return eph_keyid;
}
