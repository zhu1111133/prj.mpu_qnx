//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
//=============================================================================

#ifndef MOCK_PLUGIN_H_INCLUDED
#define MOCK_PLUGIN_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/pluginmanager/plugin.hpp"

#include "mock_base.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace pluginmanager
{

class MockCPlugin
{
public:
    MOCK_CONST_METHOD0(getVersion, uint32_t());
    MOCK_CONST_METHOD0(getName, const std::string&());
    MOCK_CONST_METHOD0(getType, EPluginType());
    MOCK_CONST_METHOD0(getServer, EServerPlugin());
};

MockCPlugin* mockCPluginPtr = nullptr;

CPlugin::CPlugin(uint32_t /*f_version*/,
                 const std::string& /*f_name*/,
                 EPluginType /*f_type*/,
                 EServerPlugin /*f_server*/)
{
}

uint32_t CPlugin::getVersion() const
{
    return mockCPluginPtr->getVersion();
}

const std::string& CPlugin::getName() const
{
    return mockCPluginPtr->getName();
}

EPluginType CPlugin::getType() const
{
    return mockCPluginPtr->getType();
}

EServerPlugin CPlugin::getServer() const
{
    return mockCPluginPtr->getServer();
}

CREATE_MOCK_INSTANCE(MockCPlugin, mockCPluginPtr);

}  // namespace pluginmanager
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_PLUGIN_H_INCLUDED
