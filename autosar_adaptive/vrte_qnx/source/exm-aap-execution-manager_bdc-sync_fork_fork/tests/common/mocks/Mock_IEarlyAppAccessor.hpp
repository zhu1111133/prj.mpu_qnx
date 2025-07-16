//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      Mock_IEarlyAppAccessor.hpp
/// @brief     Mock for the IEarlyAppAccessor class
/// @author    Denis Gurita
//====================================================================================

#ifndef MOCK_IEARLYAPPACCESSOR_HPP_
#define MOCK_IEARLYAPPACCESSOR_HPP_

#include "em_base/IEarlyAppAccessor.hpp"
#include "gmock/gmock.h"
#include "cfgldr/IConfigLoaderDriver.hpp"

namespace exm
{
namespace testing
{

class Mock_IEarlyAppAccessor : public exm::em::IEarlyAppAccessor
{
public:
    MOCK_METHOD2(GetListOfAppByRole, StdReturnType(utils::AppRole role, AppInstIds& appInstIds));
    MOCK_METHOD1(GetFullListOfApps, StdReturnType(AppInstIds& appInstIds));
    MOCK_METHOD1(GetEmProcessConfig, StdReturnType(cfgldr::EmProcessConfig& emProcessConfig));
};

} // namespace testing
} // namespace exm

#endif // MOCK_IEARLYAPPACCESSOR_HPP_
