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

#ifndef COM_SERVICE_DEPLOYMENT_TESTING_ISERVICEINTFCFG_SOMEIP_HPP
#define COM_SERVICE_DEPLOYMENT_TESTING_ISERVICEINTFCFG_SOMEIP_HPP

#include "config/IServiceIntfCfg.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace config
{
namespace testing
{
class Mock_IServiceIntfCfgSomeIp : public IServiceIntfCfgSomeIp
{
public:
    MOCK_CONST_METHOD1(getEventConfig, EventCfgSomeIp(const char* const name));
    MOCK_CONST_METHOD1(getMethodConfig, MethodCfgSomeIp(const char* const name));
    MOCK_CONST_METHOD1(getFieldConfig, FieldCfgSomeIp(const char* const name));
    MOCK_CONST_METHOD0(getDeploymentContext, DeploymentContextSomeIp&());
};

} // namespace testing
} // namespace service_deployment
} // namespace com

#endif // COM_SERVICE_DEPLOYMENT_TESTING_ISERVICEINTFCFG_SOMEIP_HPP
