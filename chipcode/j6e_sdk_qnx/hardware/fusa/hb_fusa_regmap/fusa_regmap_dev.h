/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#ifndef __HOBOT_FUSA_REGMAP_H_
#define __HOBOT_FUSA_REGMAP_H_


#define REGMAP_READY_OK         1
#define REGMAP_READY_NOT_OK     0

#define DIAG_LIB_IOC_MAGIC  'd'

#define IOCS_REGMAP_READ       _IOWR(DIAG_LIB_IOC_MAGIC, 21, int)
#define IOCS_REGMAP_WRITE      _IOWR(DIAG_LIB_IOC_MAGIC, 22, int)
#define IOCS_REGMAP_BIT_WRITE  _IOWR(DIAG_LIB_IOC_MAGIC, 23, int)


#define REGMAP_SUCC 1
#define REGMAP_MODULEID_ERR (-1)
#define REGMAP_ADDR_ERR     (-2)
#define REGMAP_MAP_ERR         (-3)
#define REGMAP_ERR             (-4)

struct hb_regmap_info {
    uint16_t module_id;
    uint32_t reg_base;
    uint32_t offset;
    uint32_t mask;
    uint32_t val;
    int16_t ret_status;
};

struct hobot_regmap {
    uint16_t module_id;
    uint64_t passwd_offset;
    struct regmap *map;
    uint8_t regmap_status;
};

int32_t hobot_fusa_regmap_probe(struct platform_device *pdev);
int32_t hobot_fusa_regmap_init(void);
int32_t hobot_fusa_regmap_set(uint16_t module_id, uint64_t passwd_offset, struct regmap *map);
#endif
