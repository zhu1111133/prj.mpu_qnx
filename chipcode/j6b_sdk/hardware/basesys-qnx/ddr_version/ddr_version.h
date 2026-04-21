#ifndef __HB_DDR_VERSION_H__
#define __HB_DDR_VERSION_H__


struct ddr_version_info {
	uint8_t sw_version[32];
	uint8_t build_time[32];
	uint8_t commit_info[32];
};

/**
 * @x0: function id
 * @x1:	command
 * @x2~@x7: parameters
 */
#define HB_DDR_VERSION_CONTROL             0x8200000d

/**
 * Get ddr version.
 * @x2: struct ddr_version_info phys address
 * @x3: struct ddr_version_info phys address
 *
 * return: x0: status, x1: ret
 */
#define HB_DDR_CMD_VERSION_GET          0x01

#endif
