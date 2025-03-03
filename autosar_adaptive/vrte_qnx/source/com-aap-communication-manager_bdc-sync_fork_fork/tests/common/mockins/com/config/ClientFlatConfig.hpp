//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO CORPORATION and ETAS GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and ETAS GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

#ifndef COM_CONFIG_CLIENT_FLAT_CONFIG_HPP
#define COM_CONFIG_CLIENT_FLAT_CONFIG_HPP

#include "config/ipc/Service.hpp"
#include "config/someip/Service.hpp"

#include <gmock/gmock.h>

namespace com
{
namespace config
{
inline namespace mockin
{
class ClientFlatConfig
{
public:
    static ClientFlatConfig& GetInstance()
    {
        static ClientFlatConfig flatCfg;
        return flatCfg;
    }

    MOCK_METHOD(someip::ProvidedServiceInstance*,
                getSomeipProvidedInstance,
                (const ara::com::InstanceIdentifier& identifier, const char* interfaceName),
                (const));
    MOCK_METHOD(someip::RequiredServiceInstance*,
                getSomeipRequiredInstance,
                (const ara::com::InstanceIdentifier& identifier, const char* interfaceName),
                (const));
    MOCK_METHOD(ipc::ProvidedServiceInstance*,
                getIpcProvidedInstance,
                (const ara::com::InstanceIdentifier& identifier, const char* interfaceName),
                (const));
    MOCK_METHOD(ipc::RequiredServiceInstance*,
                getIpcRequiredInstance,
                (const ara::com::InstanceIdentifier& identifier, const char* interfaceName),
                (const));
    MOCK_METHOD(ara::core::Result<ara::com::InstanceIdentifierContainer>,
                ResolveInstanceIDs,
                (ara::core::InstanceSpecifier));
};
} // namespace mockin
} // namespace config
} // namespace com

#endif
