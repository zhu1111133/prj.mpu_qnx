/**
 * @file hobot_vspi.h
 *
 * @NO{S21E08C05}
 * @ASIL{B}
 */

#ifndef __HOBOT_VSPI_H__
#define __HOBOT_VSPI_H__

#include "types.h"
#include <osal.h>

// define
#define MTD_NORFLASH 0
#define MTD_CAP_NORFLASH 0
#define SZ_2M 0x00200000
#define SZ_2K 0x00000800

//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
extern int32_t hb_pl320_probe(struct platform_device *pdev);

// memory
// #define GFP_KERNEL OSAL_KMALLOC_KERNEL
#define kzalloc osal_kzalloc
#define kfree osal_kfree

// log
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_dbg(fmt, ...) osal_pr_dbg(fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_info(fmt, ...) osal_pr_info(fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_warn(fmt, ...) osal_pr_warn(fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_err(fmt, ...) osal_pr_err(fmt, ##__VA_ARGS__)

// mutex
#define mutex_init osal_mutex_init
#define mutex_destroy osal_mutex_destroy
#define mutex_lock osal_mutex_lock
#define mutex_unlock osal_mutex_unlock
static inline int mutex_lock_interruptible(osal_mutex_t *lock)
{
	osal_mutex_lock(lock);
	return 0;
}

// complete
#define complete osal_complete
#define init_completion osal_complete_init
#define wait_for_completion_interruptible osal_complete_wait_interruptible
#define wait_for_completion_timeout osal_complete_wait_interruptible_timeout
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define wait_for_completion_interruptible_timeout osal_complete_wait_interruptible_timeout

// sleep
#define msecs_to_jiffies(ms) (ms)
#define jiffies_to_msecs(j) (j)
#define msleep osal_msleep

// mtd
struct erase_info {
	int erase_info;
};

struct mtd_info {
	u_char type;
	uint32_t flags;
	uint64_t size; // Total size of the MTD
	uint32_t erasesize;
	uint32_t writesize;
	char *name;
	int index;
	struct module *owner;
	int (*_erase)(struct mtd_info *mtd, struct erase_info *instr);
	int (*_read)(struct mtd_info *mtd, loff_t from, size_t len, size_t *retlen, u_char *buf);
	int (*_write)(struct mtd_info *mtd, loff_t to, size_t len, size_t *retlen, const u_char *buf);
	void *priv;
	struct device dev;
	int usecount;
	struct mtd_info *parent;
};

struct mtd_partition {
	char *name; /* identifier string */
	uint64_t size; /* partition size */
	uint64_t offset; /* offset within the master MTD space */
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct qnx_cdev cdev;
};

#define HBVSPI_MAGIC			0x56535049U	/* magic VSPI */

#define HBVSPI_CMD_GETINFO		0U			/* get mtd partitions */
#define HBVSPI_CMD_ERASE		1U
#define HBVSPI_CMD_WRITE		2U
#define HBVSPI_CMD_READ			3U
#define HBVSPI_CMD_LOCK			4U
#define HBVSPI_CMD_UNLOCK		5U
#define HBVSPI_CMD_ISLOCK		6U

#define HBVSPI_WRITE_CHECK		0U
#define HBVSPI_WRITE_UNCHECK	1U

#define HBVSPI_WRITE_SIZE 		4U
#define HBVSPI_ERASE_SIZE 		(uint32_t)SZ_2K

#define HBVSPI_MAX_PART_NAME_LEN		16
#define HBVSPI_MAX_NR_PARTS				32
/* special operations can be performed through this virtual partition */
#define HBVSPI_ORDER_PART_NAME 			"flashcmd"
#define HBVSPI_ORDER_PART_SIZE 			(uint64_t)SZ_2M
/* add the virtual length after each partition, the peer end validates the data without writing it */
#define HBVSPI_PART_SIGNATURE_EXTEND 	(uint64_t)SZ_2K

#define HBVSPI_IPC_INSTANCE				11
#define HBVSPI_IPC_SHM_DATA_SIZE		0x208000	/* 2MB + 32KB */
#define HBVSPI_IPC_BUF_DATA_SIZE		0x201000	/* 2MB + 4KB */
#define HBVSPI_IPC_TIMEOUT_MS			450000
#define HBVSPI_IPC_TIMEOUT_MS_STEP		10

/**
 * @struct hb_mtd_parttion
 * @brief used to get partition information for the flash
 * @NO{S21E08C05}
 */
struct hb_mtd_parttion {
	uint32_t magic;			/**<  magic number	*/
	uint8_t name[HBVSPI_MAX_PART_NAME_LEN];	/**<  identifier string */
	uint32_t offset;		/**<  offset within the master MTD space */
	uint32_t len;			/**<  partition size */
};

/**
 * @struct hb_vspi_header
 * @brief the header indicates the action to be performed
 * @NO{S21E08C05}
 */
struct hb_vspi_header {
	uint32_t magic;			/**<  magic number	*/
	uint32_t cmd;			/**<  operation command */
	uint32_t flag;			/**<  operation flag */
	int32_t status;			/**<  operation status */
	uint32_t offset;		/**<  flash offset */
	uint32_t len;			/**<  data length, read and write quantity, write success is 0 */
	uint32_t reserve[2];	/**<  reserve */
};

/**
 * @struct hb_vspi
 * @brief hobot vspi structure
 * @NO{S21E08C05}
 */
struct hb_vspi {
	struct mtd_info mtd;			/**< mtd device */
	struct hb_mtd_parttion hbparts[HBVSPI_MAX_NR_PARTS];	/**< hobot mtd partitions info */
	struct mtd_partition parts[HBVSPI_MAX_NR_PARTS + 1];		/**< os mtd partitions info */
	int32_t nr_parts;				/**< part number */
	osal_mutex_t lock;				/**< read, write are mutually exclusive */
	struct hb_vspi_header header;	/**< the header indicates the action to be performed */
	uint32_t header_len;			/**< the header len */
	uint32_t rw_len_max;			/**< the read write len */
	int32_t instance;				/**< handle to the ipc */
	struct completion *recv_done;	/**< completion used during receive ipc data */
	uint8_t *read_buf;				/**< buffer for mtdread buf */
	uint32_t read_len;				/**< mtd read buffer len */
	int32_t secure_write_flag;		/**< secure write flag */
};

#endif /* __HOBOT_VSPI_H__ */
