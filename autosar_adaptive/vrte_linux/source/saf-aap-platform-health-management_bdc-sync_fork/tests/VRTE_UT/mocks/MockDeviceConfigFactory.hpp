//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKIDEVICECONFIGFACTORY_HPP_INCLUDED
#define MOCKIDEVICECONFIGFACTORY_HPP_INCLUDED

#include "bosch/vrte/saf/watchdog/IDeviceConfigFactory.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace watchdog
{

class MockDeviceConfigFactory : public IDeviceConfigFactory
{
public:
    MOCK_METHOD((ara::core::Optional<IDeviceConfigFactory::DeviceConfigurations>), getDeviceConfigurations, (),
                (const, override));
};

}  // namespace watchdog
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
