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
/// @file      Mock_IFuncGroupUniqueIdTranslator.hpp
/// @brief     Declaration/Definition of Mock_IFuncGroupUniqueIdTranslator
/// @author    baetz
//====================================================================================
#ifndef MOCK_IFUNCGROUPUNIQUEIDTRANSLATOR_HPP_
#define MOCK_IFUNCGROUPUNIQUEIDTRANSLATOR_HPP_

#include "fga/IFuncGroupUniqueIdTranslator.hpp"
#include "gmock/gmock.h"

namespace exm
{

namespace testing
{

class Mock_IFuncGroupUniqueIdTranslator : public fga::IFuncGroupUniqueIdTranslator
{
public:
    MOCK_METHOD2(GetFuncGroup, StdReturnType(FuncGroupId funcGroupId, fga::FuncGroupArPath& name));

    MOCK_METHOD1(GetFuncGroupId, FuncGroupId(const char* const functionGroup));

    MOCK_METHOD3(
            GetFuncGroupState, StdReturnType(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateArPath& name));

    MOCK_METHOD2(GetFuncGroupStateId, FuncGroupStateId(FuncGroupId funcGroupId, const char* const funcGroupState));
};

} // namespace testing

} // namespace exm

#endif // MOCK_IFUNCGROUPUNIQUEIDTRANSLATOR_HPP_
