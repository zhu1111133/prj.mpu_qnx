//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdio.h>
#include "vpf_log.h"
#include "vpf_error.h"
#include "chip_module_interface.h"

vnode_module_t *vnode_find_module(hb_vnode_type vnode_type)
{
	int32_t ret;
	int32_t i;
	uint32_t size;
	vnode_module_t *vnode_module_list;

	size = vpf_get_module_list(&vnode_module_list);
	for (i = 0; i < (int32_t)size; i++) {
		if (vnode_module_list[i].vnode_type == vnode_type)
			break;
	}

	if (i == (int32_t)HB_VNODE_TYPE_MAX) {
		ret = -HBN_STATUS_INVALID_NODETYPE;
		vpf_err("wrong vnode type(%d) %s %s\n", vnode_type, vpf_err_type(ret), vpf_err_info(ret));
		return NULL;
	}

	return &vnode_module_list[i];
}
