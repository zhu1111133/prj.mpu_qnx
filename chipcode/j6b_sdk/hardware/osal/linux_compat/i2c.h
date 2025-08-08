#ifndef _OSAL_LINUX_COMPAT_I2C_H
#define _OSAL_LINUX_COMPAT_I2C_H
#include <hw/i2c.h>
#define I2C_NAME_SIZE   20

struct i2c_board_info {
    char        type[I2C_NAME_SIZE];
    unsigned short  addr;
};

struct i2c_client {
	int adapter;
	unsigned short addr;
};

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static inline int i2c_master_send(struct i2c_client *i2c_client, char *buf, int count)
{
	i2c_send_t  hdr;
	iov_t   siov[2];
	int ret = 0;
	hdr.slave.addr  = i2c_client->addr;
	hdr.slave.fmt   = (unsigned int)I2C_ADDRFMT_7BIT;
	hdr.len         = (unsigned int)count;
	hdr.stop        = 1U;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], buf, (unsigned long)count);
	ret = devctlv(i2c_client->adapter, DCMD_I2C_SEND, 2, 0, siov, NULL, NULL);
	return ret;
}
#endif /* _OSAL_LINUX_COMPAT_I2C_H */ 
