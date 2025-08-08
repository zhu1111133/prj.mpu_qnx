/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2018 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef _PROTO_H_INCLUDED
#define _PROTO_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <stdint.h>
#include <sys/neutrino.h>
#include <hw/inout.h>
#include <hw/i2c.h>
#include <drvr/hwinfo.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include <unistd.h>
#include <sys/mman.h>
#include <stdbool.h>
#include <threads.h>
#include <sys/iofunc.h>
#include "hobot-j6i2c.h"

#define	VERBOSE_QUIET       0
#define	VERBOSE_LEVEL1      1
#define	VERBOSE_LEVEL2      2
#define	VERBOSE_LEVEL4      4
#define	VERBOSE_LEVEL8      8

#define I2C_DEFAULT_CLK     24000000
#define I2C_DEFAULT_BUS_CLK_RATE    100000

#define HOBOT_SAFTY_SYS_REG (0x43850000)
#define HOBOT_SAFTY_SEL_REG (0x43810050)	/*i2c0 clk_peri*/

#define SYSCTL_SIZE    0x400
#define I2C_OFFSET_SIZE    0x400

#undef BITS_PER_LONG
#define BITS_PER_LONG		64

#ifndef DIV_ROUND_UP
#define DIV_ROUND_UP(n, d) (((n) + (d) - 1) / (d))
#endif

#define BITMAP_FIRST_WORD_MASK(start) (~0UL << ((start) & (BITS_PER_LONG - 1)))

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_03
extern int verbose;

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void i2c_slogf(const unsigned Verbose, const unsigned verbose, const char *fmt, ...);

#undef dev_dbg
#undef dev_info
#undef dev_warn
#undef dev_err

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define dev_dbg(dev, msg, ...) \
		i2c_slogf((unsigned int)(dev)->verbose, _SLOG_DEBUG1, msg, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define dev_info(dev, msg, ...) \
		i2c_slogf((unsigned int)(dev)->verbose, _SLOG_INFO, msg, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define dev_warn(dev, msg, ...) \
		i2c_slogf((unsigned int)(dev)->verbose, _SLOG_WARNING, msg, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define dev_err(dev, msg, ...) \
		i2c_slogf((unsigned int)(dev)->verbose, _SLOG_ERROR, msg, ##__VA_ARGS__)

#define I2C_SMBUS_BLOCK_MAX	32	/* As specified in SMBus standard */

//typedef struct dw_i2c_dev dw_i2c_dev;

/*flags for the client struct: */
#define I2C_CLIENT_PEC		0x04	/* Use Packet Error Checking */
#define I2C_CLIENT_TEN		0x10	/* we have a ten bit chip address */
					/* Must equal I2C_M_TEN below */
#define I2C_CLIENT_SLAVE	0x20	/* we are the slave */
#define I2C_CLIENT_HOST_NOTIFY	0x40	/* We want to use I2C host notify */
#define I2C_CLIENT_WAKE		0x80	/* for board_info; true iff can wake */
#define I2C_CLIENT_SCCB		0x9000	/* Use Omnivision SCCB protocol */
					/* Must match I2C_M_STOP|IGNORE_NAK */


/* To determine what functionality is present */

#define I2C_FUNC_I2C			0x00000001
#define I2C_FUNC_10BIT_ADDR		0x00000002
#define I2C_FUNC_PROTOCOL_MANGLING	0x00000004 /* I2C_M_IGNORE_NAK etc. */
#define I2C_FUNC_SMBUS_PEC		0x00000008
#define I2C_FUNC_NOSTART		0x00000010 /* I2C_M_NOSTART */
#define I2C_FUNC_SLAVE			0x00000020
#define I2C_FUNC_SMBUS_BLOCK_PROC_CALL	0x00008000 /* SMBus 2.0 */
#define I2C_FUNC_SMBUS_QUICK		0x00010000
#define I2C_FUNC_SMBUS_READ_BYTE	0x00020000
#define I2C_FUNC_SMBUS_WRITE_BYTE	0x00040000
#define I2C_FUNC_SMBUS_READ_BYTE_DATA	0x00080000
#define I2C_FUNC_SMBUS_WRITE_BYTE_DATA	0x00100000
#define I2C_FUNC_SMBUS_READ_WORD_DATA	0x00200000
#define I2C_FUNC_SMBUS_WRITE_WORD_DATA	0x00400000
#define I2C_FUNC_SMBUS_PROC_CALL	0x00800000
#define I2C_FUNC_SMBUS_READ_BLOCK_DATA	0x01000000
#define I2C_FUNC_SMBUS_WRITE_BLOCK_DATA 0x02000000
#define I2C_FUNC_SMBUS_READ_I2C_BLOCK	0x04000000 /* I2C-like block xfer  */
#define I2C_FUNC_SMBUS_WRITE_I2C_BLOCK	0x08000000 /* w/ 1-byte reg. addr. */
#define I2C_FUNC_SMBUS_HOST_NOTIFY	0x10000000

#define I2C_FUNC_SMBUS_BYTE		(I2C_FUNC_SMBUS_READ_BYTE | \
					 I2C_FUNC_SMBUS_WRITE_BYTE)
#define I2C_FUNC_SMBUS_BYTE_DATA	(I2C_FUNC_SMBUS_READ_BYTE_DATA | \
					 I2C_FUNC_SMBUS_WRITE_BYTE_DATA)
#define I2C_FUNC_SMBUS_WORD_DATA	(I2C_FUNC_SMBUS_READ_WORD_DATA | \
					 I2C_FUNC_SMBUS_WRITE_WORD_DATA)
#define I2C_FUNC_SMBUS_BLOCK_DATA	(I2C_FUNC_SMBUS_READ_BLOCK_DATA | \
					 I2C_FUNC_SMBUS_WRITE_BLOCK_DATA)
#define I2C_FUNC_SMBUS_I2C_BLOCK	(I2C_FUNC_SMBUS_READ_I2C_BLOCK | \
					 I2C_FUNC_SMBUS_WRITE_I2C_BLOCK)

#define I2C_FUNC_SMBUS_EMUL		(I2C_FUNC_SMBUS_QUICK | \
					 I2C_FUNC_SMBUS_BYTE | \
					 I2C_FUNC_SMBUS_BYTE_DATA | \
					 I2C_FUNC_SMBUS_WORD_DATA | \
					 I2C_FUNC_SMBUS_PROC_CALL | \
					 I2C_FUNC_SMBUS_WRITE_BLOCK_DATA | \
					 I2C_FUNC_SMBUS_I2C_BLOCK | \
					 I2C_FUNC_SMBUS_PEC)


struct i2c_msg {
    uint16_t addr;     // slave addr
    uint16_t flags;
#define I2C_M_RD    0x0001
#define I2C_M_TEN		0x0010	/* this is a ten bit chip address */
#define I2C_M_RECV_LEN		0x0400	/* length will be first received byte */
#define I2C_M_NO_RD_ACK		0x0800	/* if I2C_FUNC_PROTOCOL_MANGLING */
#define I2C_M_IGNORE_NAK	0x1000	/* if I2C_FUNC_PROTOCOL_MANGLING */
#define I2C_M_REV_DIR_ADDR	0x2000	/* if I2C_FUNC_PROTOCOL_MANGLING */
#define I2C_M_NOSTART		0x4000	/* if I2C_FUNC_NOSTART */
#define I2C_M_STOP		0x8000	/* if I2C_FUNC_PROTOCOL_MANGLING */

    uint16_t len;
    uint8_t *buf;
};


typedef struct _i2c_ocb {
    iofunc_ocb_t        hdr;
    unsigned            bus_speed;
    i2c_status_t        status;
} i2c_ocb_t;

/*
    BEWARE: this _i2c_dev must exactly match _i2c_dev defined in lib/i2c/master/proto.h
*/
typedef struct _i2c_dev {
    iofunc_attr_t       hdr;
    dispatch_t          *dpp;
    resmgr_context_t    *ctp;
    int                 id;
    i2c_master_funcs_t  mfuncs;

    void                *buf;
    unsigned            buflen;
    unsigned            bus_speed;
    unsigned            default_bus_speed;
    unsigned            verbosity;

    void                *hdl;
} i2c_dev_t;

#define writel(v, a)  out32((uintptr_t)a, (uint32_t)v)
#define readl(a)      in32((uintptr_t)a)

void *hobot_j6i2c_init(int argc, char *argv[]);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void hobot_j6i2c_fini(void *hdl);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int hobot_j6i2c_set_slave_addr(void *hdl, unsigned int addr, i2c_addrfmt_t fmt);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int hobot_j6i2c_set_bus_speed(void *hdl, unsigned int speed, unsigned int *ospeed);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int hobot_j6i2c_version_info(i2c_libversion_t *version);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int hobot_j6i2c_driver_info(void *hdl, i2c_driver_info_t *info);
i2c_status_t hobot_j6i2c_recv(void *hdl, void *buf, unsigned int len,
		unsigned int stop);
i2c_status_t hobot_j6i2c_send(void *hdl, void *buf, unsigned int len,
		unsigned int stop);

#endif /* _PROTO_H_INCLUDED */

