/**
 * @file hobot_vspi.h
 *
 * @NO{S21E08C05}
 * @ASIL{B}
 */

#ifndef __HOBOT_VSPI_H__
#define __HOBOT_VSPI_H__

#include <linux/mtd/mtd.h>
#include <linux/mtd/partitions.h>
#include <linux/sizes.h>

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
#define HBVSPI_MAX_NR_PARTS				64
/* special operations can be performed through this virtual partition */
#define HBVSPI_ORDER_PART_NAME 			"flashcmd"
#define HBVSPI_ORDER_PART_SIZE 			(uint64_t)SZ_2M
/* add the virtual length after each partition, the peer end validates the data without writing it */
#define HBVSPI_PART_SIGNATURE_EXTEND 	(uint64_t)SZ_2K

#define HBVSPI_IPC_INSTANCE				0
#define HBVSPI_IPC_SHM_DATA_SIZE		0x208000	/* 2MB + 32KB */
#define HBVSPI_IPC_BUF_DATA_SIZE		0x201000	/* 2MB + 4KB */
#define HBVSPI_IPC_TIMEOUT_MS			100000		/* 100s */
#define HBVSPI_IPC_TIMEOUT_US			(HBVSPI_IPC_TIMEOUT_MS * 1000)
#define HBVSPI_IPC_TIMEOUT_US_STEP		10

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
	struct mtd_info *mtd;			/**< mtd device */
	struct hb_mtd_parttion hbparts[HBVSPI_MAX_NR_PARTS];	/**< hobot mtd partitions info */
	struct mtd_partition parts[HBVSPI_MAX_NR_PARTS];		/**< os mtd partitions info */
	struct mutex lock;				/**< read, write are mutually exclusive */
	struct hb_vspi_header header;	/**< the header indicates the action to be performed */
	uint32_t header_len;			/**< the header len */
	uint32_t rw_len_max;			/**< the read write len */
	int32_t instance;				/**< handle to the ipc */
	struct completion *recv_done;	/**< completion used during receive ipc data */
	uint8_t *read_buf;				/**< buffer for mtdread buf */
	uint32_t read_len;				/**< mtd read buffer len */
};

#endif /* __HOBOT_VSPI_H__ */
