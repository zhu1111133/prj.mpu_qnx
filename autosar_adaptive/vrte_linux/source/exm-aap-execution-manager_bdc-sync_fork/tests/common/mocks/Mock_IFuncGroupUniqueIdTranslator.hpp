//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Mock_IFuncGroupUniqueIdTranslator.hpp
/// @brief     Declaration/Definition of Mock_IFuncGroupUniqueIdTranslator
/// @author    baetz
//=============================================================================
#ifndef MOCK_IFUNCGROUPUNIQUEIDTRANSLATOR_HPP_
#define MOCK_IFUNCGROUPUNIQUEIDTRANSLATOR_HPP_

#include "fga/IFuncGroupUniqueIdTranslator.hpp"
#include "gmock/gmock.h"

namespace exm {

namespace testing {

class Mock_IFuncGroupUniqueIdTranslator : public fga::IFuncGroupUniqueIdTranslator
{
public:

    MOCK_METHOD2(GetFuncGroup, StdReturnType(FuncGroupId funcGroupId, fga::FuncGroupName& name));

    MOCK_METHOD1(GetFuncGroupId, FuncGroupId(const char * const functionGroup));

    MOCK_METHOD3(GetFuncGroupState, StdReturnType(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateName& name));

    MOCK_METHOD2(GetFuncGroupStateId, FuncGroupStateId(FuncGroupId funcGroupId, const char * const funcGroupState));

};


}  // namespace testing

}  // namespace exm



#endif // MOCK_IFUNCGROUPUNIQUEIDTRANSLATOR_HPP_
