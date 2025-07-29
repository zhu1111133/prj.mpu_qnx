//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef ARA_CORE_MOCK_INITIALIZATION_H
#define ARA_CORE_MOCK_INITIALIZATION_H

#include <ara/core/result.h>
#include <gmock/gmock.h>

namespace ara
{
namespace core
{
inline namespace mock
{
class Mock_AraCoreInitialization
{
public:
    MOCK_METHOD0(Initialize, ara::core::Result<void>());
    MOCK_METHOD0(Deinitialize, ara::core::Result<void>());
};
} // namespace mock
} // namespace core
} // namespace ara

#endif // ARA_CORE_MOCK_INITIALIZATION_H
