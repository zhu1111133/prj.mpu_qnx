#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define KB(x) ((x) * 1024)
#define QUICKBOOT_SAVE_EYE_BUFFER_MAGIC (0xB13BDAEDUL)
#define DDRSYS_MAX 3
#define EYE_BUFFER_SIZE (KB(8)/4)

struct ddrsys_user_config {
	uint32_t magic;
	uint32_t crc;
	uint32_t inline_ecc;
	uint32_t reserved[13];
};

struct ddr_training_eye_buffer_onesys {
	uint32_t read_eye_buffer[EYE_BUFFER_SIZE];
	uint32_t write_eye_buffer[EYE_BUFFER_SIZE];
};

struct ddr_quickboot_save_buffer_head {
	uint32_t magic;
	uint32_t valid;
	uint32_t ddrc_version;
	uint32_t ddrp_version;
	uint32_t board_id;
	uint32_t crc;
	uint32_t reserved[32];
};

struct ddr_quickboot_save_buffer {
	struct ddr_quickboot_save_buffer_head head;
	struct ddr_training_eye_buffer_onesys eye_buff[3];
};

struct ddr_quickboot_array {
	struct ddrsys_user_config user_config;
	struct ddr_quickboot_save_buffer save_buffer;
};

int read_data(const char* file_path, struct ddr_quickboot_array* array) {
	FILE* file = fopen(file_path, "rb");
	if (!file) {
		perror("Failed to open file");
		return -1;
	}

	if (fread(array, sizeof(struct ddr_quickboot_array), 1, file) != 1) {
		fclose(file);
		return -1;
	}

	fclose(file);
	return 0;
}

// 生成 CRC32 查找表
void generate_crc32_table(uint32_t *crc_table) {
	uint32_t polynomial = 0xEDB88320;
	for (uint32_t i = 0; i < 256; i++) {
		uint32_t crc = i;
		for (uint32_t j = 8; j > 0; j--) {
			if (crc & 1) {
				crc = (crc >> 1) ^ polynomial;
			} else {
				crc >>= 1;
			}
		}
		crc_table[i] = crc;
	}
}

// 计算 CRC32 校验值
uint32_t crc32(uint8_t *data, size_t length) {
	static uint32_t crc_table[256] = {0};
	static int table_generated = 0;

	if (!table_generated) {
		generate_crc32_table(crc_table);
		table_generated = 1;
	}

	uint32_t crc = 0xFFFFFFFF;
	for (size_t i = 0; i < length; i++) {
		uint8_t byte = data[i];
		crc = (crc >> 8) ^ crc_table[(crc ^ byte) & 0xFF];
	}
	return crc ^ 0xFFFFFFFF;
}

void print_ddr_eye_buffer(uint32_t* eye_buffer, uint32_t size)
{
	uint32_t i;
	uint32_t first_index;
	uint32_t para_count;
	uint8_t para[64];
	uint32_t para32;
	uint32_t one_read_count;

	while (*eye_buffer != 0 && size != 0) {
		first_index = *eye_buffer;
		para_count = first_index & 0xff;
		eye_buffer++;
		size--;

		i = 0;
		while (para_count != 0) {
			para32 = *eye_buffer;
			eye_buffer++;

			if (para_count >= 4) {
				para_count -= 4;
				one_read_count = 4;
			} else {
				one_read_count = para_count;
				para_count = 0;
			}

			while (one_read_count) {
				para[i] = para32 & 0xff;
				para32 >>= 8;
				one_read_count--;
				i++;
			}
		}
		printf("DDRC: PMU: 0x%x", first_index);
		for (i = 0; i < (first_index & 0xff); i++) {
			printf(" 0x%x", para[i]);
		}
		printf("\n");
	}
	if (size == 0) {
		printf("this buffer may corrupt\n");
	}
}

int main(int argc, char* argv[]) {
	if (argc < 2) {
		printf("Usage: %s <binary_file_path>\n", argv[0]);
		return 1;
	}

	struct ddr_quickboot_array array;
	uint32_t i;

	if (read_data(argv[1], &array) != 0) {
		printf("Error reading data\n");
		return 1;
	}

	// Calculate CRC on the head excluding the CRC field itself
	uint32_t orig_crc = array.save_buffer.head.crc;
	uint32_t cacl_crc;

	array.save_buffer.head.crc = 0;
	cacl_crc = crc32((uint8_t *)&array.save_buffer, sizeof(struct ddr_quickboot_save_buffer));

	if (cacl_crc != orig_crc) {
		printf("orig_crc CRC: 0x%x\n", orig_crc);
		printf("Calculated CRC: 0x%x\n", cacl_crc);
		return -1;
	}

	if (array.save_buffer.head.magic != QUICKBOOT_SAVE_EYE_BUFFER_MAGIC) {
		printf("magic 0x%x not correct\n", array.save_buffer.head.magic);
		return -1;
	}

	for (i = 0; i < DDRSYS_MAX; i++) {
		/* print "0x02200000 : Starting Device init" first to indict onesys begin */
		printf("DDRC: PMU: 0x02200000\n");
		print_ddr_eye_buffer(array.save_buffer.eye_buff[i].read_eye_buffer, EYE_BUFFER_SIZE);
		print_ddr_eye_buffer(array.save_buffer.eye_buff[i].write_eye_buffer, EYE_BUFFER_SIZE);

		/* print "0x02290000: "PMU10: Starting LP3\n" end to indict onesys  end */
		printf("DDRC: PMU: 0x02290000\n");
	}

	return 0;

}
