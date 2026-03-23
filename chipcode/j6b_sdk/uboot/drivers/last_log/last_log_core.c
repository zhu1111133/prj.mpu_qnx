#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <last_log.h>

/* CRC32 implementation */
static uint32_t crc32_table[256];

static void init_crc32_table(void)
{
	static bool table_initialized = false;
	uint32_t polynomial = 0xEDB88320;
	uint32_t i, j;
	uint32_t c;

	if (table_initialized)
		return;

	for (i = 0; i < 256U; i++) {
		c = i;
		for (j = 0; j < 8U; j++) {
			if (c & 1U)
				c = polynomial ^ (c >> 1);
			else
				c = c >> 1;
		}
		crc32_table[i] = c;
	}

	table_initialized = true;
}

static uint32_t calc_crc32(uint8_t *data, uint32_t length)
{
	uint32_t crc = 0xFFFFFFFF;
	uint32_t i;

	init_crc32_table();

	for (i = 0; i < length; i++) {
		crc = crc32_table[(crc ^ data[i]) & 0xFFU] ^ (crc >> 8);
	}

	return crc ^ 0xFFFFFFFF;
}

/**
 * Copy current stage log into a region
 *
 * @param src_buf   Pointer to source log buffer
 * @param src_len   Length of source log buffer
 * @param src_wp    Write pointer offset of source log buffer
 * @param dst_buf   Pointer to destination region
 * @param dst_len   Size of destination region
 * @param stage_id  Stage identifier
 * @param calc_crc  Whether to calculate and store CRC32 (true = calculate, false = set 0)
 *
 * @return 0 on success
 *         -1 if src_buf or dst_buf is NULL
 *         -2 if dst_len or src_len or src_wp is invalid
 *         -3 if stage_id is invalid
 *         other negative values for implementation-defined errors
 */
int last_log_copy_to_region(const void *src_buf, uint32_t src_len, uint32_t src_wp, void *dst_buf,
			    uint32_t dst_len, uint32_t stage_id, bool calc_crc)
{
	struct last_log_header *hdr = NULL;
	uint32_t data_len = 0;
	uint32_t crc = 0;

	if (src_buf == NULL || dst_buf == NULL) {
		return -1;
	}
	if (src_len == 0U || src_wp > src_len || (dst_len <= sizeof(struct last_log_header))) {
		return -2;
	}
	if (stage_id >= (uint32_t)STAGE_MAX || stage_id == (uint32_t)STAGE_INVALID) {
		return -3;
	}

	/* Calculate actual data length */
	data_len = (src_len < (dst_len - (uint32_t)sizeof(struct last_log_header))) ?
			   src_len : (dst_len - (uint32_t)sizeof(struct last_log_header));

	if (data_len == 0U || dst_len < (sizeof(struct last_log_header) + data_len)) {
		return -2;
	}

	/* Initialize header */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
	hdr = (struct last_log_header *)dst_buf;
	memset(hdr, 0, sizeof(struct last_log_header));
	hdr->magic = LAST_LOG_MAGIC;
	hdr->version = LAST_LOG_VERSION;
	hdr->stage_id = stage_id;
	hdr->length = data_len;
	hdr->crc = 0;

	/* Copy from src_wp position backward to the beginning, then from the end of buffer to src_wp position */
	if (data_len <= src_wp) {
		/* All data is before src_wp position */
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
		memcpy(hdr->data, (const char *)src_buf + src_wp - data_len, data_len);
	} else {
		/* Need to wrap around the circular buffer */
		uint32_t first_part_len = src_wp;
		uint32_t second_part_len = data_len - src_wp;

		/* Copy from beginning of buffer for second part */
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
		memcpy(hdr->data, (const char *)src_buf + src_len - second_part_len, second_part_len);
		/* Copy from beginning to src_wp for first part */
		if (first_part_len > 0U) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
			memcpy(hdr->data + second_part_len, (const char *)src_buf, first_part_len);
		}
	}

	/* Calculate CRC if requested */
	if (calc_crc && data_len > 0U) {
		crc = calc_crc32((uint8_t *)hdr->data, data_len);
		hdr->crc = crc;
	}

	return 0;
}

int spl_uboot_last_log_save(void)
{
	struct console_record_header *header = (struct console_record_header *)CONFIG_CONSOLE_RECORD_OUT_WP;

	if (CONFIG_CONSOLE_RECORD_OUT_ADDR == 0 || CONFIG_CONSOLE_RECORD_OUT_SIZE == 0 ||
	    CONFIG_HOBOT_LAST_LOG_ADDR == 0 || CONFIG_HOBOT_LAST_LOG_SIZE == 0) {
		printf("Last log is not supported\n");
		return 0;
	}

	memset((void *)CONFIG_HOBOT_LAST_LOG_ADDR, 0, CONFIG_HOBOT_LAST_LOG_SIZE);

	if (header->magic != CONSOLE_RECORD_MAGIC) {
		printf("No last log found\n");
		return 0;
	}

	return last_log_copy_to_region((const void *)CONFIG_CONSOLE_RECORD_OUT_ADDR,
				       CONFIG_CONSOLE_RECORD_OUT_SIZE, CONFIG_CONSOLE_RECORD_OUT_SIZE,
				       (void *)CONFIG_HOBOT_LAST_LOG_ADDR, CONFIG_HOBOT_LAST_LOG_SIZE,
				       STAGE_SPL, false);
}
