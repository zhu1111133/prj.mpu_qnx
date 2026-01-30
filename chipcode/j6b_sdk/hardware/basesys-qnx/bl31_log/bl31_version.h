#ifndef __HB_LOG_H__
#define __HB_LOG_H__

struct hb_bl31_verion_t {
	char build_msg[256];
	char version[256];
};

/**
 * @x0: function id
 * @x1:	command
 * @x2~@x7: parameters
 */
#define HB_SIP_VERSION_CONTROL             0x8200000b

/**
 * Get bl31 version.
 * @x2: struct hb_bl31_verison phys address
 *
 * return: x0: status, x1: ret
 */
#define HB_SIP_CMD_VERSION_GET          0x01

#endif
