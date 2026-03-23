//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/
#include "canhal/can_hal.h"
#include "canhal/hobot_can_hal.h"
#ifdef __cplusplus
    extern "C" {
    #endif
/**
 * @brief init
 *
 * @return int
 */
//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
int canInit()
{
  return canInit_();
}

/**
 * @brief
 *
 * @return int
 */
//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
void canDeInit()
{
  canDeInit_();
}

/**
 * @brief
 *
 * @param target
 * @param data
 * @return int
 */
//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
int canRecvMsgRaw(const char *target, uint8_t *rx_buf, struct pack_info *pack)
{
  //coverity[autosar_cpp14_a5_2_2_violation:SUPPRESS]
  return canRecvMsgRaw_(target, rx_buf, (hobot::canhal::Pack_Info*)(pack));
}

/**
 * @brief
 *
 * @param target
 * @param data
 * @return int
 */
//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
int canSendMsgRaw(const char *target, uint8_t *tx_buf, struct pack_info *pack)
{
  //coverity[autosar_cpp14_a5_2_2_violation:SUPPRESS]
   return canSendMsgRaw_(target, tx_buf, (hobot::canhal::Pack_Info*)(pack));
}

/**
 * @brief
 *
 * @param target
 * @param data
 * @return int
 */
//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
int canRecvMsgFrame(const char *target, struct canframe *frame, struct pack_info *pack)
{
  //coverity[autosar_cpp14_a5_2_2_violation:SUPPRESS]
  return canRecvMsgFrame_(target, (hobot::canhal::CanFrame*)(frame), (hobot::canhal::Pack_Info*)(pack));
}


/**
 * @brief
 *
 * @param target
 * @param data
 * @return int
 */
//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
int canSendMsgFrame(const char *target, struct canframe *frame, struct pack_info *pack)
{
  //coverity[autosar_cpp14_a5_2_2_violation:SUPPRESS]
  return canSendMsgFrame_(target, (hobot::canhal::CanFrame*)(frame), (hobot::canhal::Pack_Info*)(pack));
}

//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
int canSendMsgConfig(const char *target, Can_Config_Filter_Type *filter, struct pack_info *pack)
{
  //coverity[autosar_cpp14_a5_2_2_violation:SUPPRESS]
  return canSendMsgConfig_(target, (hobot::canhal::Can_Config_Filter_Type*)(filter), (hobot::canhal::Pack_Info*)(pack));
}
#ifdef __cplusplus
  }
#endif

