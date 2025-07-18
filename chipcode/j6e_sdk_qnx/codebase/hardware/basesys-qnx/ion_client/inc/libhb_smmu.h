/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HOBOT_SMMU_API_H
#define HOBOT_SMMU_API_H

#include "osal.h"

struct smmu_attach_dev_data {
	uint32_t reg_base;
	int32_t sid;
	uint32_t reserved[8];
};

struct smmu_detach_dev_data {
	int32_t sid;
	uint32_t reserved[9];
};

struct smmu_map_pages_data {
	dma_addr_t  phys_addr;
	uint64_t	vaddr;
	size_t      size;
	int32_t     sid;
    int32_t     port;
	uint32_t    reserved[2];
};

struct smmu_unmap_pages_data {
	dma_addr_t  phys_addr;
	uint64_t	vaddr;
	size_t	  size;
	int32_t	 sid;
	uint32_t	 reserved[3];
};

struct smmu_va_to_pa {
	dma_addr_t  phys_addr;
	uint64_t	vaddr;
	size_t	  size;
	int32_t	 sid;
	uint32_t	 reserved[3];
};

#define SMMU_IOC_MAGIC  0x53U //"S"

#define HOBOT_SMMU_DEV_ATTACH	   _IOWR(SMMU_IOC_MAGIC, 1U, struct smmu_attach_dev_data)

#define HOBOT_SMMU_DEV_DETACH	   _IOWR(SMMU_IOC_MAGIC, 2U, struct smmu_detach_dev_data)

#define HOBOT_SMMU_MAP_PAGES		_IOWR(SMMU_IOC_MAGIC, 3U, struct smmu_map_pages_data)

#define HOBOT_SMMU_UNMAP_PAGES		_IOWR(SMMU_IOC_MAGIC, 4U, struct smmu_unmap_pages_data)

#define HOBOT_SMMU_IOVA_TO_PA		_IOWR(SMMU_IOC_MAGIC, 5U, struct smmu_va_to_pa)

int32_t hobot_smmu_init(void);
void hobot_smmu_deinit(void);
int32_t hobot_smmu_attach_dev(uint32_t reg_base, int32_t *sid);
int32_t hobot_smmu_detach_dev(int32_t sid);
int32_t hobot_smmu_vaddr_to_pa(int32_t sid, uint64_t vaddr, size_t size,
		dma_addr_t *phys_addr);
struct device_node* hobot_smmu_get_device_by_base(uint32_t reg_base);

#endif /* HOBOT_SMMU_API_H */