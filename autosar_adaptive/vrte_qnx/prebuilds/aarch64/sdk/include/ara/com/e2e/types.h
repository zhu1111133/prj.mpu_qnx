//==================================================================================================
//  C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
//  Copyright (c) 2021-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
//=============================================================================

#ifndef E2E_TYPES_H_INCLUDED
#define E2E_TYPES_H_INCLUDED

#include "ara/com/e2e/e2e_error_domain.h"

namespace ara
{
namespace com
{
namespace e2e
{
/**
 * \brief The ProfileCheckStatus represents the results of the E2E check.
 *
 * \remark
 * @ID{[SWS_CM_EXT_90421_1]}
 */
enum class ProfileCheckStatus : std::uint8_t
{
    kOk            = 0, ///< The checks of the sample were successful (including counter check).
    kRepeated      = 1, ///< Sample has a repeated counter.
    kWrongSequence = 2, ///< Sample counter jump was bigger than the allowed delta.
    kError         = 3, ///< Error not related to counters occurred (e.g. wrong crc, wrong length, wrong Data ID).
    kCheckDisabled      ///< No E2E check status available (no E2E protection is configured).
};

/**
 * \brief The SMState represents the state the E2E supervision after the most recent check of the sample(s).
 *
 * \remark
 * @ID{[SWS_CM_EXT_90422_1]}
 */
enum class SMState : uint8_t
{
    kValid,         ///< Communication is functioning properly according to E2E checks, sample(s) can be used.
    kNoData,        ///< No data have been received from the publisher at all.
    kInit,          ///< SMState is initializing. Not enough data to switch state. Sample(s) cannot be used.
    kInvalid,       ///< Too few E2E checks yielded OK or to many yielded ERROR. Sample(s) cannot be used
    kStateMDisabled ///<  No E2E state machine available (no statemachine is configured).
};

/**
 * @brief Definition of E2EErrorCode.
 *
 * @remark
 * @ID{[SWS_CM_EXT_10470_1]}
 */
using E2EErrorCode = E2EErrc;

/**
 * @brief Definition of DataID.
 *
 * @remark
 * @ID{[SWS_CM_EXT_10470_1]}
 */
using DataID = uint32_t;

/**
 * @brief Definition of E2EErrorCode.
 *
 * @remark
 * @ID{[SWS_CM_EXT_10470_1]}
 */
using MessageCounter = uint32_t;

} // namespace e2e
} // namespace com
} // namespace ara

#endif // E2E_TYPES_H_INCLUDED
