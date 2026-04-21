//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: hbn_vpf_interface_qnx_legacy.c
 * @
 * @NO{S09E05C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#include "hbn_vpf_interface.h"
#include "hbn_vpf_interface_qnx_legacy.h"


/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode attribute
 *
 * @param[in] void *attr: vnode attribute
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd
 * @param[in] size_t: data size
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
hobot_status hbn_vnode_set_attr_i(hbn_vnode_handle_t vnode_fd, void *attr, size_t size)
{
	return hbn_vnode_set_attr_s(vnode_fd, attr, size);
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get vnode attribute
 *
 * @param[in] vnode_fd: vnode fd
 * @param[in] size_t: data size
 * @param[out] *attr: vnode attribute
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
hobot_status hbn_vnode_get_attr_i(hbn_vnode_handle_t vnode_fd, void *attr, size_t size)
{
	return hbn_vnode_get_attr_s(vnode_fd, attr, size);
}
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode extra attribute
 *
 * @param[in] *attr: vnode attribute
 * @param[in] vnode_fd: vnode fd
 * @param[in] size_t: data size
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
hobot_status hbn_vnode_set_attr_ex_i(hbn_vnode_handle_t vnode_fd, void *attr, size_t size)
{
	return hbn_vnode_set_attr_ex_s(vnode_fd, attr, size);
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get extra vnode attribute
 *
 * @param[in] vnode_fd: vnode fd
 * @param[in] size_t: data size
 * @param[out] *attr: vnode attribute
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
hobot_status hbn_vnode_get_attr_ex_i(hbn_vnode_handle_t vnode_fd, void *attr, size_t size)
{
	return hbn_vnode_get_attr_ex_s(vnode_fd, attr, size);
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode output channel attribute
 *
 * @param[in] *attr: vnode attribute
 * @param[in] ochn_id: output channel id
 * @param[in] vnode_fd: vnode fd
 * @param[in] size_t: data size
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
hobot_status hbn_vnode_set_ochn_attr_i(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, void *attr, size_t size)
{
	return hbn_vnode_set_ochn_attr_s(vnode_fd, ochn_id, attr, size);
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode output channel attribute
 *
 * @param[in] *attr: vnode attribute
 * @param[in] ochn_id: output channel id
 * @param[in] vnode_fd: vnode fd
 * @param[in] size_t: data size
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
hobot_status hbn_vnode_set_ochn_attr_ex_i(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, void *attr, size_t size)
{
	return hbn_vnode_set_ochn_attr_ex_s(vnode_fd, ochn_id, attr, size);
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief get vnode output channel attribute
 *
 * @param[in] ochn_id: output channel id
 * @param[in] vnode_fd: vnode fd
 * @param[out] void *attr: vnode attribute
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
hobot_status hbn_vnode_get_ochn_attr_i(hbn_vnode_handle_t vnode_fd, uint32_t ochn_id, void *attr, size_t size)
{
	return hbn_vnode_get_ochn_attr_s(vnode_fd, ochn_id, attr, size);
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode input channel attribute
 *
 * @param[in] *attr: vnode attribute
 * @param[in] ochn_id: input channel id
 * @param[in] vnode_fd: vnode fd
 * @param[in] size_t: data size
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
hobot_status hbn_vnode_set_ichn_attr_i(hbn_vnode_handle_t vnode_fd, uint32_t ichn_id, void *attr, size_t size)
{
	return hbn_vnode_set_ichn_attr_s(vnode_fd, ichn_id, attr, size);
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode input channel attribute
 *
 * @param[in] *attr: vnode attribute
 * @param[in] ochn_id: input channel id
 * @param[in] vnode_fd: vnode fd
 * @param[in] size_t: data size
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
hobot_status hbn_vnode_set_ichn_attr_ex_i(hbn_vnode_handle_t vnode_fd, uint32_t ichn_id, void *attr, size_t size)
{
  return hbn_vnode_set_ichn_attr_ex_s(vnode_fd, ichn_id, attr, size);
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief set vnode input channel attribute
 *
 * @param[in] ochn_id: input channel id
 * @param[in] vnode_fd: vnode fd
 * @param[in] size_t: data size
 * @param[out] *attr: vnode attribute
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
hobot_status hbn_vnode_get_ichn_attr_i(hbn_vnode_handle_t vnode_fd, uint32_t ichn_id, void *attr, size_t size)
{
	return hbn_vnode_get_ichn_attr_s(vnode_fd, ichn_id, attr, size);
}