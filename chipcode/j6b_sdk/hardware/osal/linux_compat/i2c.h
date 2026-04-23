#ifndef _OSAL_LINUX_COMPAT_I2C_H
#define _OSAL_LINUX_COMPAT_I2C_H
#include <hw/i2c.h>
#define I2C_NAME_SIZE   20
#define I2C_LOCK_TIMEOUT_MS   500
#define I2C_LOCK_TRYSTEP_MS   20

struct i2c_adapter {
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	int fd;
	osal_atomic_t cnt;
};

struct i2c_board_info {
	char type[I2C_NAME_SIZE];
	unsigned short  addr;
};

struct i2c_client {
	unsigned short addr;
	char name[I2C_NAME_SIZE];
	struct i2c_adapter *adapter;
	uint16_t flags;
};


//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct i2c_msg {
	uint16_t addr;		/* slave address			*/
	uint16_t flags;
#define I2C_M_RD		0x0001	/* read data, from slave to master */
					/* I2C_M_RD is guaranteed to be 0x0001! */
#define I2C_M_TEN		0x0010	/* this is a ten bit chip address */
#define I2C_M_RECV_LEN		0x0400	/* length will be first received byte */
#define I2C_M_NO_RD_ACK		0x0800	/* if I2C_FUNC_PROTOCOL_MANGLING */
#define I2C_M_IGNORE_NAK	0x1000	/* if I2C_FUNC_PROTOCOL_MANGLING */
#define I2C_M_REV_DIR_ADDR	0x2000	/* if I2C_FUNC_PROTOCOL_MANGLING */
#define I2C_M_NOSTART		0x4000	/* if I2C_FUNC_NOSTART */
#define I2C_M_STOP		0x8000	/* if I2C_FUNC_PROTOCOL_MANGLING */
	uint16_t len;		/* msg length				*/
	uint8_t *buf;		/* pointer to msg data			*/
};

static inline struct i2c_adapter *i2c_get_adapter(int nr)
{
	struct i2c_adapter *adap;
	char str[I2C_NAME_SIZE] = {0};
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	adap = (struct i2c_adapter *)osal_calloc(1, sizeof(struct i2c_adapter));
	if (adap == NULL) {
		return NULL;
	}
	(void)snprintf(str, sizeof(str), "/dev/i2c%d", nr);
	adap->fd = open(str, O_RDWR);
	if (adap->fd < 0) {
		osal_free(adap);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		return NULL;
	}
	osal_atomic_set(&adap->cnt, 0);
	return adap;
}

static inline struct i2c_client *
i2c_new_client_device(struct i2c_adapter *adap, struct i2c_board_info const *info) 
{
	struct i2c_client *client;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	client = (struct i2c_client *)osal_calloc(1, sizeof(struct i2c_client));
	if (client != NULL) {
		(void)strncpy(client->name, info->type, I2C_NAME_SIZE - 1);
		client->name[I2C_NAME_SIZE - 1] = '\0';
		client->adapter = adap;
		client->addr = info->addr;
		osal_atomic_inc(&adap->cnt);
	}
	return client;
}

static inline void i2c_unregister_device(struct i2c_client *client)
{
	if(client != NULL) {
		if(client->adapter != NULL) {
			osal_atomic_dec(&client->adapter->cnt);
			if(client->adapter->cnt == 0) {
				if(client->adapter->fd > 0)
					close(client->adapter->fd);
				osal_free(client->adapter);
				client->adapter = NULL;
			}
		}
		osal_free(client);
		client = NULL;
	}
}

static inline void i2c_put_adapter(struct i2c_adapter *adap)
{
	if(adap != NULL) {
		if(adap->cnt == 0) {
			if(adap->fd > 0)
				close(adap->fd);
			osal_free(adap);
		}
	}
}

static inline int i2c_flock_check(struct i2c_adapter *adap, unsigned int timeout_ms)
{
	int ret = 0;
	unsigned int timeuse = 0;
	while(timeuse <= timeout_ms) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		ret = flock(adap->fd, LOCK_EX | LOCK_NB);
		if (ret < 0) {
			osal_msleep(I2C_LOCK_TRYSTEP_MS);
			timeuse += (unsigned int)I2C_LOCK_TRYSTEP_MS;
			continue;
		} else {
			flock(adap->fd, LOCK_UN);
			break;
		}
	}
	if(ret < 0)
		osal_pr_warn("camsys i2c try flock use%dms\n", timeuse);
	return ret;
}

static inline int i2c_devctlv(int32_t fd, int dcmd, int sparts, int rparts,
		const iov_t *sv, const iov_t *rv)
{
	int32_t ret = EOK;
	uint32_t timeuse = 0;
	do {
		ret = devctlv(fd, dcmd, sparts, rparts, sv, rv, NULL); /* PRQA S ALL */
		if (ret != EAGAIN)
			break;
		osal_msleep(I2C_LOCK_TRYSTEP_MS);
		timeuse += (uint32_t)I2C_LOCK_TRYSTEP_MS;
	} while (timeuse <= (uint32_t)I2C_LOCK_TIMEOUT_MS);
	return ret;
}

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
	//i2c_flock_check(i2c_client->adapter, I2C_LOCK_TIMEOUT_MS);
	//ret = devctlv(i2c_client->adapter->fd, DCMD_I2C_SEND, 2, 0, siov, NULL, NULL);
	ret = i2c_devctlv(i2c_client->adapter->fd, DCMD_I2C_SEND, 2, 0, siov, NULL);
	return ret == 0 ? count : -ret;
}

//Only support num1/2, num = 1 sendmessage, num=2 sendrecveive message
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static inline int i2c_transfer(struct i2c_adapter *adap, struct i2c_msg *msgs, int num)
{
	int ret = 0;
	iov_t   siov[2];
	switch (num) {
	case 1: {
		i2c_send_t  hdr_s;
		hdr_s.slave.addr	= msgs[0].addr;
		hdr_s.slave.fmt		= (unsigned int)I2C_ADDRFMT_7BIT;
		hdr_s.len			= (unsigned int)msgs[0].len;
		hdr_s.stop			= 1U;
		SETIOV(&siov[0], &hdr_s, sizeof(hdr_s));
		SETIOV(&siov[1], msgs[0].buf, (unsigned long)msgs[0].len);
		//i2c_flock_check(adap, I2C_LOCK_TIMEOUT_MS);
		//ret = devctlv(adap->fd, DCMD_I2C_SEND, 2, 0, siov, NULL, NULL);
		ret = i2c_devctlv(adap->fd, DCMD_I2C_SEND, 2, 0, siov, NULL);
		break;
	}
	case 2: {
		if((msgs[1].flags & (uint16_t)I2C_M_RD) == (uint16_t)0) {
			osal_pr_err("i2c_transfer use error, must read message from slave\n");
			return -1;
		}
		iov_t   riov[2];
		i2c_sendrecv_t  hdr_sr;
		hdr_sr.slave.addr	= msgs[0].addr;
		hdr_sr.slave.fmt	= (unsigned int)I2C_ADDRFMT_7BIT;
		hdr_sr.send_len		= (unsigned int)msgs[0].len;
		hdr_sr.recv_len		= (unsigned int)msgs[1].len;
		hdr_sr.stop			= 1U;
		SETIOV(&siov[0], &hdr_sr, sizeof(hdr_sr));
		SETIOV(&siov[1], msgs[0].buf, (unsigned long)msgs[0].len);
		SETIOV(&riov[0], &hdr_sr, sizeof(hdr_sr));
		SETIOV(&riov[1], msgs[1].buf, (unsigned long)msgs[1].len);
		//i2c_flock_check(adap, I2C_LOCK_TIMEOUT_MS);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//ret = devctlv(adap->fd, DCMD_I2C_SENDRECV, 2, 2, siov, riov, NULL);
		ret = i2c_devctlv(adap->fd, DCMD_I2C_SENDRECV, 2, 2, siov, riov);
		break;
	}
	default:
		return -1;
	}
	return ret == 0 ? num : -ret;
}
#endif /* _OSAL_LINUX_COMPAT_I2C_H */ 
