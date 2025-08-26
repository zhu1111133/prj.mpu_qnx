//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      InstanceSpecCfg.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2021
//=============================================================================

#include "config/InstanceSpecCfg.hpp"

#include "ara/com/com_error_domain.h"

#include <mutex>

namespace com
{
namespace config
{
std::mutex g_manifestMutex;

InstanceSpecCfg& InstanceSpecCfg::get()
{
    static InstanceSpecCfg l_instance;
    return l_instance;
}

void InstanceSpecCfg::addSpecifierEntry(const ara::core::InstanceSpecifier& f_specifier,
                                        const ara::com::InstanceIdentifier& f_identifier)
{
    std::lock_guard<std::mutex> lk(g_manifestMutex);
    auto l_specifierFound = m_instanceMap.find(f_specifier);
    if (l_specifierFound != m_instanceMap.end())
    {
        l_specifierFound->second.insert(f_identifier);
    }
    else
    {
        ara::core::Set<ara::com::InstanceIdentifier> l_identifierSet;
        l_identifierSet.insert(f_identifier);
        m_instanceMap.emplace(f_specifier, std::move(l_identifierSet));
    }
}

ara::core::Result<ara::com::InstanceIdentifierContainer> InstanceSpecCfg::ResolveInstanceIDs(
    const ara::core::InstanceSpecifier& f_specifier) const
{
    std::lock_guard<std::mutex> lk(g_manifestMutex);
    ara::com::InstanceIdentifierContainer instContainer;

    auto l_specifierFound = m_instanceMap.find(f_specifier);

    if (l_specifierFound != m_instanceMap.end())
    {
        instContainer = ara::com::InstanceIdentifierContainer(l_specifierFound->second.begin(),
                                                              l_specifierFound->second.end());
    }
    else
    {
        return ara::core::Result<ara::com::InstanceIdentifierContainer>::FromError(
            ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
    }

    return ara::core::Result<ara::com::InstanceIdentifierContainer>::FromValue(std::move(instContainer));
}

} // namespace config
} // namespace com

/**
 * @brief Provision of ResolveInstanceIDs in ara::com::runtime namespace.
 */
namespace ara
{
namespace com
{
namespace runtime
{
ara::core::Result<ara::com::InstanceIdentifierContainer> ResolveInstanceIDs(ara::core::InstanceSpecifier modelName)
{
    return ::com::config::InstanceSpecCfg::get().ResolveInstanceIDs(modelName);
}

} // namespace runtime
} // namespace com
} // namespace ara
