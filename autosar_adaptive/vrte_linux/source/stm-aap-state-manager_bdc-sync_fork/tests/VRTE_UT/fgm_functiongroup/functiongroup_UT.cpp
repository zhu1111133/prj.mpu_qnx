//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/fgm_functiongroup/functiongroup_UT.cpp
/// @brief     TestCase implementation of function group class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/fgm/functiongroup.hpp"

#include "bosch/vrte/stm/eh/mock_eventhandler.h"
#include "bosch/vrte/stm/fgm/mock_ifunctiongroupmanager.h"
#include "bosch/vrte/stm/fgm/mock_ifunctiongroupplugin.h"
#include "bosch/vrte/stm/mock_logging.h"
#include "bosch/vrte/stm/pluginmanager/mock_ipluginmanager.h"

#include "gmock/gmock.h"
#include <string>

using ::testing::_;
using ::testing::Return;
using namespace bosch::vrte::stm::eh::testing;
using namespace bosch::vrte::stm::fgm::testing;
using namespace bosch::vrte::stm::pluginmanager::testing;
using namespace bosch::vrte::stm::testing;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{

/// @brief Subclass of CFunctionGroup in order to implement some pure-virtual methods.
class CFunctionGroupTest : public fgm::CFunctionGroup
{
public:
    CFunctionGroupTest(const std::string&              f_name,
                       const std::string&              f_pluginName,
                       eh::CIEventHandler&             f_eh,
                       pluginmanager::CIPluginManager& f_pluginManager,
                       fgm::CIFunctionGroupManager&    f_fgm)
        : fgm::CFunctionGroup(f_name, f_pluginName, f_eh, f_pluginManager, f_fgm)
    {
    }

    void stateChangeResult(const std::string& /*f_fgName*/, const std::string& /*f_state*/, bool /*f_success*/) {}
    void setState(const std::string& /*f_state*/) {}
    void requestGetInitialMachineStateTransitionResult() {}
};

class FunctionGroup_Test : public ::testing::Test
{
public:
    void SetUp() override
    {
        m_mockPlugin            = std::make_shared<CMockIFunctionGroupPlugin>();
        m_mockPluginInvalidType = std::make_shared<CInvalidPlugin>();
    }

    std::shared_ptr<fgm::CFunctionGroup> createFunctionGroup(const std::string& f_fgName,
                                                             const std::string& f_pluginName)
    {
        EXPECT_CALL(m_mockPluginManager, get(pluginmanager::EServerPlugin::fgm, f_pluginName))
            .WillOnce(Return(m_mockPlugin));
        EXPECT_CALL(m_mockPluginManager, unload(pluginmanager::EServerPlugin::fgm, f_pluginName)).Times(1);

        return std::make_shared<CFunctionGroupTest>(f_fgName, f_pluginName, m_mockEventHandler, m_mockPluginManager,
                                                    m_mockFunctionGroupManager);
    }

    std::shared_ptr<fgm::CFunctionGroup> createFunctionGroupWithExpiredPlugin(const std::string& f_fgName,
                                                                              const std::string& f_pluginName)
    {
        EXPECT_CALL(m_mockPluginManager, get(pluginmanager::EServerPlugin::fgm, f_pluginName))
            .WillOnce(Return(std::weak_ptr<fgm::CIFunctionGroupPlugin>()));
        EXPECT_CALL(m_mockPluginManager, unload(pluginmanager::EServerPlugin::fgm, f_pluginName)).Times(1);

        return std::make_shared<CFunctionGroupTest>(f_fgName, f_pluginName, m_mockEventHandler, m_mockPluginManager,
                                                    m_mockFunctionGroupManager);
    }

    std::shared_ptr<fgm::CFunctionGroup> createFunctionGroupWithInvalidSubclassPlugin(const std::string& f_fgName,
                                                                                      const std::string& f_pluginName)
    {
        EXPECT_CALL(m_mockPluginManager, get(pluginmanager::EServerPlugin::fgm, f_pluginName))
            .WillOnce(Return(m_mockPluginInvalidType));
        EXPECT_CALL(m_mockPluginManager, unload(pluginmanager::EServerPlugin::fgm, f_pluginName)).Times(1);

        return std::make_shared<CFunctionGroupTest>(f_fgName, f_pluginName, m_mockEventHandler, m_mockPluginManager,
                                                    m_mockFunctionGroupManager);
    }

protected:
    class CInvalidPlugin : public pluginmanager::CIPlugin
    {
    public:
        uint32_t getVersion() const override
        {
            return 1;
        };
        const std::string& getName() const override
        {
            return m_name;
        }
        pluginmanager::EPluginType getType() const override
        {
            return pluginmanager::EPluginType::stateMachine;
        }
        pluginmanager::EServerPlugin getServer() const override
        {
            return pluginmanager::EServerPlugin::fgm;
        }

    private:
        std::string m_name{"invalid"};
    };

    CMockEventHandler                          m_mockEventHandler;
    CMockIPluginManager                        m_mockPluginManager;
    CMockIFunctionGroupManager                 m_mockFunctionGroupManager;
    std::shared_ptr<CMockIFunctionGroupPlugin> m_mockPlugin;
    std::shared_ptr<CInvalidPlugin>            m_mockPluginInvalidType;
};

/// <dt>Description</dt><dd>Test the funcion group get function group name</dd>
/// <dt>Expected result</dt><dd>Get function group name can call successfully.</dd>
TEST_F(FunctionGroup_Test, getFGName_nameProvied)
{
    auto fg = createFunctionGroup("fg_name_abc", "plugin_name_abc");
    EXPECT_EQ(fg->getName(), "fg_name_abc");
}

/// <dt>Description</dt><dd>Test the funcion group call acceptEvent</dd>
/// <dt>Expected result</dt><dd>acceptEvent can call successfully.</dd>>
TEST_F(FunctionGroup_Test, acceptEvent_eventProvied)
{
    auto fg = createFunctionGroup("fg_name_abc", "plugin_name_abc");
    EXPECT_CALL(*m_mockPlugin, acceptEvent(1234, "abcd")).Times(1);
    fg->acceptEvent(1234, "abcd");
}

/// <dt>Description</dt><dd>Test the funcion group call acceptEvent when plugin pointer is expired</dd>
/// <dt>Expected result</dt><dd>No action is taken.</dd>>
TEST_F(FunctionGroup_Test, acceptEvent_pluginExpired_noAction)
{
    auto fg = createFunctionGroupWithExpiredPlugin("fg_name_abc", "plugin_name_abc");
    EXPECT_CALL(*m_mockPlugin, acceptEvent(_, _)).Times(0);
    fg->acceptEvent(1234, "abcd");
}

/// <dt>Description</dt><dd>Test the funcion group call acceptEvent when plugin pointer is expired</dd>
/// <dt>Expected result</dt><dd>No action is taken.</dd>>
TEST_F(FunctionGroup_Test, acceptEvent_pluginInvalidType_noAction)
{
    auto fg = createFunctionGroupWithInvalidSubclassPlugin("fg_name_abc", "plugin_name_abc");
    fg->acceptEvent(1234, "abcd");
}

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
