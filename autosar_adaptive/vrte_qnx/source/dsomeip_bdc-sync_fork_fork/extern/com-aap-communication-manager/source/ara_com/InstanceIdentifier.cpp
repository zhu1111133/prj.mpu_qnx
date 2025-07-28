//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH, ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ara/com/com_error_domain.h"
#include "ara/com/types.h"
#include "com/Types.hpp"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized" //SEM: Added to avoid 'may be used uninitialized' error in <regex>
#include <regex>
#pragma GCC diagnostic pop

namespace ara
{
namespace com
{
bool stringToUint16(uint16_t& value, const std::string& str)
{
    try
    {
        auto convertedValue{std::stoul(str)};
        if (convertedValue > static_cast<uint64_t>(UINT16_MAX))
        {
            return false;
        }
        value = static_cast<uint16_t>(convertedValue);
    }
    catch (const std::exception&)
    {
        return false;
    }
    return true;
}

bool stringToUint32(uint32_t& value, const std::string& str)
{
    try
    {
        auto convertedValue{std::stoull(str)};
        if (convertedValue > UINT32_MAX)
        {
            return false;
        }
        value = static_cast<uint32_t>(convertedValue);
    }
    catch (const std::exception&)
    {
        return false;
    }
    return true;
}

ara::core::StringView InstanceIdentifier::ToString() const
{
    return (ara::core::StringView{idString_});
}

InstanceIdentifier::operator std::string() const
{
    return idString_;
}

bool InstanceIdentifier::operator==(const InstanceIdentifier& other) const
{
    return (deploymentType_ == other.deploymentType_) && (instanceId_ == other.instanceId_)
           && (serviceId_ == other.serviceId_);
}

bool InstanceIdentifier::operator!=(const InstanceIdentifier& other) const
{
    return (!(*this == other));
}

bool InstanceIdentifier::operator<(const InstanceIdentifier& other) const
{
    if (deploymentType_ < other.deploymentType_)
    {
        return true;
    }
    else if (deploymentType_ == other.deploymentType_)
    {
        if (serviceId_ < other.serviceId_)
        {
            return true;
        }
        else if (serviceId_ == other.serviceId_)
        {
            return instanceId_ < other.instanceId_;
        }
    }
    return false;
}

ara::core::Result<InstanceIdentifier> InstanceIdentifier::Create(ara::core::StringView serializedFormat) noexcept
{
    try
    {
        InstanceIdentifier instance(serializedFormat);
        return ara::core::Result<InstanceIdentifier>::FromValue(instance);
    }
    catch (const ara::com::ComException& e)
    {
        return ara::core::Result<InstanceIdentifier>::FromError(e.Error());
    }
}

bool InstanceIdentifier::checkAndSetMembers(ara::core::StringView instanceIdentifierString)
{
    std::string deploymentAsString;
    std::string instanceIdAsString;
    std::string serviceIdAsString;
    try
    {
        std::regex pattern("(?:([a-z]+):)?([0-9]+|any|all)(?::([0-9]+))?", std::regex_constants::icase);
        std::cmatch matches;
        if (!std::regex_match(instanceIdentifierString.data(), matches, pattern))
        {
            return false;
        }

        deploymentAsString = std::string(matches[1U]);
        instanceIdAsString = std::string(matches[2U]);
        serviceIdAsString  = std::string(matches[3U]);

        // Convert to lower
        std::transform(deploymentAsString.begin(),
                       deploymentAsString.end(),
                       deploymentAsString.begin(),
                       [](unsigned char c) { return std::tolower(static_cast<int>(c)); });
        std::transform(instanceIdAsString.begin(),
                       instanceIdAsString.end(),
                       instanceIdAsString.begin(),
                       [](unsigned char c) { return std::tolower(static_cast<int>(c)); });
    }
    catch (const std::regex_error&)
    {
        return false;
    }

    if (deploymentAsString == "someip")
    {
        deploymentType_ = ara::com::DeploymentType::SOME_IP;
    }
    else if (deploymentAsString == "ipc")
    {
        deploymentType_ = ara::com::DeploymentType::IPC;
    }
    else if (deploymentAsString == "implicit" || deploymentAsString.empty())
    {
        deploymentType_ = ara::com::DeploymentType::IMPLICIT;
    }
    else
    {
        return false;
    }

    if (instanceIdAsString == "all" || instanceIdAsString == "any")
    {
        instanceId_ = ::com::ALL_INSTANCE_IDS;
    }
    else if (!stringToUint32(instanceId_, instanceIdAsString))
    {
        return false;
    }
    // Check if the InstanceID is greater or equal than 0xFFFF, and if so, return false if the deployment is not IMPLICIT.
    if ((deploymentType_ != ara::com::DeploymentType::IMPLICIT) && (instanceId_ >= 0xFFFFU)
        && (instanceId_ != ::com::ALL_INSTANCE_IDS))
    {
        return false;
    }

    if (serviceIdAsString.empty() || deploymentType_ == ara::com::DeploymentType::IMPLICIT)
    {
        serviceId_ = INVALID_SERVICE_ID;
    }
    else
    {
        if (!stringToUint16(serviceId_, serviceIdAsString))
        {
            return false;
        }
        if (serviceId_ == INVALID_SERVICE_ID)
        {
            return false;
        }
    }
    if (!serviceIdAsString.empty() && deploymentType_ == ara::com::DeploymentType::IMPLICIT)
    {
        serviceId_ = INVALID_SERVICE_ID;
        return false;
    }

    idString_ = instanceIdentifierString.data();

    return true;
}

} // namespace com
} // namespace ara
