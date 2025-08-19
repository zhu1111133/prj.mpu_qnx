//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
//=============================================================================

#ifndef MOCK_CCONFIGSTORAGE_H_INCLUDED
#define MOCK_CCONFIGSTORAGE_H_INCLUDED

#include "bosch/vrte/stm/ecucfg/nmconfig.hpp"
#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{

class MockCNMConfig : public CNMConfig
{
public:
    MOCK_METHOD2(addNetworkHandleToFunctionGroupStateMapping,
                 void(const std::string f_networkhandle, const std::string f_functiongroupstate));
    MOCK_METHOD2(addNetworkHandleToInstanceIdMapping, void(const std::string f_networkhandle, uint32_t f_instanceid));
};

static MockCNMConfig* mockCNMConfigPtr = nullptr;

CNMConfig::CNMConfig() {}

CNMConfig::~CNMConfig() {}

void CNMConfig::addNetworkHandleToFunctionGroupStateMapping(const std::string f_networkhandle,
                                                            const std::string f_functiongroupstate)
{
    mockCNMConfigPtr->addNetworkHandleToFunctionGroupStateMapping(f_networkhandle, f_functiongroupstate);
}

void CNMConfig::addNetworkHandleToInstanceIdMapping(const std::string f_networkhandle, uint32_t f_instanceid)
{
    mockCNMConfigPtr->addNetworkHandleToInstanceIdMapping(f_networkhandle, f_instanceid);
}

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif
