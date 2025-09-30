#ifndef IMPL_TYPE_EREACTIONIDCOMSTATUS_H
#define IMPL_TYPE_EREACTIONIDCOMSTATUS_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_ereactionidcomstatus.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using EReactionIdComStatus = enum class EReactionIdComStatus:int32_t {
                                EFIDREACTIONID_STATUS_OK = 0, 
                                EFIDREACTIONID_STATUS_E2E_COUNTER_ERROR = -1, 
                                EFIDREACTIONID_STATUS_E2E_CRC_ERROR = -2, 
                                EFIDREACTIONID_STATUS_EINC_LINK_ERROR = -3, 
                                EFIDREACTIONID_STATUS_EINC_REV_ERROR = -4, 
                                EFIDREACTIONID_STATUS_SYSTEM_ERROR = -5
                              };

#endif

