#include "gpio-i2c.h"

int gpio_i2c_init(struct i2c_dev *dev)
{
	char str[32];
    (void)snprintf(str, sizeof(str), "/dev/i2c%d", dev->bus);
    dev->fd = open(str, O_RDWR);
    if (dev->fd < 0) {
        osal_pr_err("open %s failed\n", str);
        return -ENODEV;
    }
    osal_mutex_init(&dev->mutex);
	return 0;
}

int gpio_i2c_write(struct i2c_dev *dev, uint offset, const uint8_t *buffer,
		 uint32_t len)
{
    iov_t       siov[3];
    i2c_send_t  hdr;
    uint8_t    reg_addr_char = (uint8_t)((uint8_t)offset & (uint8_t)0xFFU);

    osal_mutex_lock(&dev->mutex);

    hdr.slave.addr = dev->slave_addr;
    hdr.slave.fmt = (unsigned int)I2C_ADDRFMT_7BIT;
    hdr.len = (unsigned int)sizeof(reg_addr_char) + len;
    hdr.stop = 1;

    SETIOV(&siov[0], &hdr, sizeof(hdr));
    SETIOV(&siov[1], &reg_addr_char, sizeof(reg_addr_char));
//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	SETIOV(&siov[2], (void *)buffer, len);

	if(devctlv(dev->fd, DCMD_I2C_SEND, 3, 0, siov, NULL, NULL) == EOK) {
		osal_mutex_unlock(&dev->mutex);
		return 0;
	} else {
		osal_mutex_unlock(&dev->mutex);
		return -ENOERROR;
	}
}

int gpio_i2c_read(struct i2c_dev *dev, uint offset, uint8_t *buffer, uint32_t len)
{

	iov_t           siov[2], riov[2];
	i2c_sendrecv_t  hdr;
	unsigned char   reg_addr_char;
	reg_addr_char   = (unsigned char)offset & 0xFFU;

	osal_mutex_lock(&dev->mutex);

	hdr.slave.addr  = dev->slave_addr;
	hdr.slave.fmt   = (unsigned int)I2C_ADDRFMT_7BIT;
	hdr.send_len    = (unsigned int)sizeof(reg_addr_char);
	hdr.recv_len    = len;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &reg_addr_char, sizeof(reg_addr_char));

	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], buffer, len);

//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (devctlv(dev->fd, DCMD_I2C_SENDRECV, 2, 2, siov, riov, NULL) == EOK) {
		osal_mutex_unlock(&dev->mutex);
		return 0;
	} else {
		osal_mutex_unlock(&dev->mutex);
		osal_pr_err("read slave_addr %x reg_addr_char %x failed\n", hdr.slave.addr, reg_addr_char);
		return -ENOERROR;
    }
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void gpio_i2c_release(struct i2c_dev *dev)
{
    close(dev->fd);
    osal_mutex_destroy(&dev->mutex);
}