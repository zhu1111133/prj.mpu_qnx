//==============================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------------------------------
// copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#ifndef TIMESTAMP_PROVIDER_H
#define TIMESTAMP_PROVIDER_H

#include <ara/idsm/common.h>
#include <functional>

namespace ara
{
namespace idsm
{

// {SWS_AIDSM_20101}
///@brief interface to register callback that provides timestamp from user application
///@param[in] callback function that provides timestamp from user application
void RegisterTimestampProvider(std::function<TimestampType()> callback);

// API for compatibility with previous releases.
// This is currently the deprecated API and will be the obsolete API in the future.
inline void registerTimestampProvider(std::function<TimestampType()> callback)
{
    RegisterTimestampProvider(callback);
}

} // namespace idsm
} // namespace ara

#endif // TIMESTAMP_PROVIDER_H
