//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef _MOCK_IShutdownAccessor_HPP_INCLUDED
#define _MOCK_IShutdownAccessor_HPP_INCLUDED

#include "gmock/gmock.h"

#include "fga/IShutdownAccessor.hpp"

#include <stdint.h>

namespace exm
{
namespace testing
{

class Mock_IShutdownAccessor : public fga::IShutdownAccessor {
 public:
  MOCK_METHOD3(GetListOfFuncGroupIds, StdReturnType(FuncGroupId * const funcGroupIdList, uint32_t *funcGroupIdListSize, const uint32_t funcGroupIdListMaxSize));
};

}
}

#endif
