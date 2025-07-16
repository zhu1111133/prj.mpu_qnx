/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef SMMU_COMMON_H
#define SMMU_COMMON_H

#include "sizes.h"
#include "osal.h"

unsigned long __ffs(unsigned long word);
unsigned long __fls(unsigned long word);

static inline bool of_property_read_bool(const struct device_node *np,
					 const char *propname)
{
	struct property *prop = of_find_property(np, propname, NULL);

	return (prop != NULL) ? true : false;
}


#endif /*SMMU_COMMON_H*/