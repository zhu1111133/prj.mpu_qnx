//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#ifndef INC_HOBOT_EP_DRV_HBMEM_PC_ALLOC_H_
#define INC_HOBOT_EP_DRV_HBMEM_PC_ALLOC_H_
#ifdef __linux__
#include <linux/ioctl.h>
#include <linux/types.h>
#include <ion.h>
#else
#include <sys/ioctl.h>
#include <sys/types.h>
#endif

/**
 * @struct hbmem_cmd_data
 * @brief hbmem cmd data
 * @NO{S21E04C02I}
 */
struct hbmem_cmd_data {
	uint64_t size;		/**< the buffer size*/
	uint64_t phys;		/**< the physical address*/
	int32_t share_fd;	/**< the share fd*/
};

/**
 * @struct ion_handle
 * @brief Define the descriptor of ion handle data
 * @NO{S21E04C01I}
 */
struct ion_handle {
	int32_t id;			/**< ion handle id*/
	int32_t share_id;	/**< ion share handle id*/
	int32_t *vaddr;		/**< virtual address*/
};

/**
 * @struct ion_phy_data_pac
 * @brief Define the descriptor of ion phy pac data
 * @NO{S21E04C01I}
 */
struct ion_phy_data_pac {
	ion_user_handle_t handle;	/**< ion handle id.*/
	uint64_t paddr;				/**< padder of the buffer.*/
	uint64_t len;				/**< the buffer size.*/
	uint64_t reserved;			/**< reserved.*/
};

struct ion_data_pac{
	uint32_t message_flag;	/**< messahe flag use for handshake,
							 * range:[0,1]; default: 0
							 */
	uint32_t cmd;			/**< command.
							 * range:[0, ); default: 0
							 */
	uint32_t cmd_custom;	/**< custom command.
							 * range:[0, ); default: 0
							 */
	void *client;			/**< pointer of ion client in EP */
	union {
		struct ion_fd_data fd;	/**< ion fd data structure @ion_fd_data*/
		struct ion_allocation_data allocation;	/**< ion alloc data structure @ion_allocation_data*/
		struct ion_handle_data handle;		/**< ion handle data structure @ion_handle_data*/
		struct ion_custom_data custom;		/**< ion custom data structure @ion_custom_data*/
		struct ion_share_handle_data share_hd;	/**< ion share handle data structure @ion_share_handle_data*/
		struct ion_share_info_data share_info;	/**< ion share info data structure @ion_share_info_data*/
		struct ion_phy_data_pac phy_data;	/**< ion phy pac data structure @ion_phy_data_pac*/
	}data;		/**< union for data within use space and kernel space */
	char module_name[64];	/**< the module name */
	int32_t return_value;	/**< the return value from EP.
							 * range:( ,0]; default: 0 */
	uint32_t crc_value;		/**< the crc value for ion data
							 * range:[0, ]; default: 0
							 */
};

#define ION_IOC_OPEN  _IO(ION_IOC_MAGIC, 17U)	/**< ion driver device open command */

#define ION_IOC_FD_RELEASE  _IO(ION_IOC_MAGIC, 18U)	/**< ion driver share fd release command*/

#define ION_IOC_RELEASE  _IO(ION_IOC_MAGIC, 19U)	/**< ion driver device relase command*/

#define ION_IOC_MAP_KERNEL _IO(ION_IOC_MAGIC, 20U)	/**< ion driver map kernel virtual address command */

#define ION_IOC_UNMAP_KERNEL _IO(ION_IOC_MAGIC, 21U)	/**< ion driver unmap kernel virtual address commad */

#define HOBOT_HBMEM_PMEM_IOC_MAGIC   0x46U
#define HOBOT_HBMEM_PMEM_IOC_ALLOC_MEM        _IOWR(HOBOT_HBMEM_PMEM_IOC_MAGIC, 0U, struct hbmem_cmd_data)
#define HOBOT_HBMEM_PMEM_IOC_FREE_MEM         _IOWR(HOBOT_HBMEM_PMEM_IOC_MAGIC, 1U, struct hbmem_cmd_data)
#define HOBOT_HBMEM_PMEM_IOC_INVAILD_MEM      _IOWR(HOBOT_HBMEM_PMEM_IOC_MAGIC, 2U, struct hbmem_cmd_data)
#define HOBOT_HBMEM_PMEM_IOC_FLUSH_MEM        _IOWR(HOBOT_HBMEM_PMEM_IOC_MAGIC, 3U, struct hbmem_cmd_data)


#endif /* INC_HOBOT_EP_DRV_HBMEM_PC_ALLOC_H_ */

