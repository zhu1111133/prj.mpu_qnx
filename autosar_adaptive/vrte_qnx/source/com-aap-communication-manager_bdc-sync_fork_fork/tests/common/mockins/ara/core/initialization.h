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

#ifndef ARA_CORE_INITIALIZATION_H_
#define ARA_CORE_INITIALIZATION_H_

#include "mocks/ara/core/Mock_initialization.h"

namespace ara
{
namespace core
{
inline namespace mockin
{
std::unique_ptr<Mock_AraCoreInitialization> Mock_AraCoreInitialization_ptr;

ara::core::Result<void> Initialize() noexcept
{
    return mockin::Mock_AraCoreInitialization_ptr->Initialize();
}
ara::core::Result<void> Deinitialize() noexcept
{
    return mockin::Mock_AraCoreInitialization_ptr->Deinitialize();
}

} // namespace mockin
} // namespace core
} // namespace ara

#endif // ARA_CORE_INITIALIZATION_H_
