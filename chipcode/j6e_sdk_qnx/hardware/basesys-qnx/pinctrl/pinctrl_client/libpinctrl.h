#ifndef __LIBPINCTRL_H_
#define __LIBPINCTRL_H_

#define PINCTRL_NAME_MAX (40)
typedef struct {
	int index;
	char state[PINCTRL_NAME_MAX];
} pinctrl_packet_t;

#define DCMD_CMD_CODE               201
#define DCMD_PINCTRL_SET            \
	__DIOTF(_DCMD_MISC, DCMD_CMD_CODE + 1, pinctrl_packet_t)

#endif