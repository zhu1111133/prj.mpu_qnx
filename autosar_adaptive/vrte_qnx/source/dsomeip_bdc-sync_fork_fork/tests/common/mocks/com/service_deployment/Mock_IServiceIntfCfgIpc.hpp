//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Mock_IProxyEvent.hpp
/// @brief     Declaration/Definition of Mock_IProxyEvent
/// @author    crg2fe
//=============================================================================

#ifndef COM_SERVICE_DEPLOYMENT_TESTING_ISERVICEINTFCFG_IPC_HPP
#define COM_SERVICE_DEPLOYMENT_TESTING_ISERVICEINTFCFG_IPC_HPP

#include "config/IServiceIntfCfg.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace config
{
namespace testing
{
class Mock_IServiceIntfCfgIpc : public IServiceIntfCfgIpc
{
public:
    MOCK_CONST_METHOD1(getEventConfig, EventCfgIpc(const char* const name));
    MOCK_CONST_METHOD1(getMethodConfig, MethodCfgIpc(const char* const name));
    MOCK_CONST_METHOD1(getFieldConfig, FieldCfgIpc(const char* const name));
    MOCK_CONST_METHOD0(getDeploymentContext, DeploymentContextIpc&());
};

} // namespace testing
} // namespace service_deployment
} // namespace com

#endif // COM_SERVICE_DEPLOYMENT_TESTING_ISERVICEINTFCFG_IPC_HPP
