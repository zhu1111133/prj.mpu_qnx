#ifndef IMPL_TYPE_CM_CAMPAIGNFAILURETYPE_H
#define IMPL_TYPE_CM_CAMPAIGNFAILURETYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_cm_campaignfailuretype.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using CM_CampaignFailureType = enum class CM_CampaignFailureType:uint8_t {
                                  kUCMError = 0x01U, 
                                  kInvalidVehiclePackageManifest = 0x02U, 
                                  kSubordinateNotAvailableOnTheNetwork = 0x03U, 
                                  kVehicleStateManagerCommunicationError = 0x04U, 
                                  kVehicleDriverInterfaceCommunicationError = 0x05U, 
                                  kCampaignCancelled = 0x06U
                                };

#endif

