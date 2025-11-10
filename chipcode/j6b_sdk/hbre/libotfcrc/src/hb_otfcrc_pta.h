#ifndef HOBOT_OTFCRC_PTA_H
#define HOBOT_OTFCRC_PTA_H

/**
 * @def HB_OTFCRC_UUID
 * otfcrc pta uuid
 */
#define HB_OTFCRC_UUID                                                 \
	{                                                              \
		0xaebd1406, 0x0579, 0x4890,                            \
		{                                                      \
			0xbe, 0x02, 0xd5, 0x7d, 0x48, 0x66, 0x82, 0x9d \
		}                                                      \
	}

/**
 * @def OTFCRC_PTA_NAME
 * otfcrc pta name
 */
#define OTFCRC_PTA_NAME "hb_otfcrc.pta"

/**
 * @def TA_OTFCRC_CMD_INIT
 */
#define TA_OTFCRC_CMD_INIT 0

/**
 * @def TA_OTFCRC_CMD_GETCRC
 */
#define TA_OTFCRC_CMD_GETCRC 1

/**
 * @def TA_OTFCRC_CMD_CHECKCRC
 */
#define TA_OTFCRC_CMD_CHECKCRC 2

#endif
