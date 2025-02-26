/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "ara/com/com_error_domain.h"
#include "ara/com/types.h"
#include "ara/core/instance_specifier.h"
#include "utils/HashFnv1a.hpp"

#include <map>

namespace ara
{
namespace com
{
const InstanceIdentifier InstanceIdentifier::Any(AnyStringID);

ara::core::StringView InstanceIdentifier::ToString() const
{
    return (ara::core::StringView{idString_});
}

bool InstanceIdentifier::operator==(const InstanceIdentifier& other) const
{
    // Use a couple of heuristics to check whether both instances are equal
    using ::com::utils::HashFnv1a32;

    // Both instanceIds have an identical deployment
    if (deploymentType_ == other.deploymentType_)
    {
        // Both instanceIds were constructed via string
        if (deploymentType_ == DeploymentType::UNKNOWN)
        {
            return (idString_ == other.idString_);
        }
        // Both instanceIds were constructed via (Start-)FindService
        else
        {
            return (id_ == other.id_);
        }
    }
    // This instanceId was constructed via string and the other via (Start-)FindService
    else if (deploymentType_ == DeploymentType::UNKNOWN)
    {
        if (other.deploymentType_ == DeploymentType::IPC)
        {
            return (HashFnv1a32(idString_.data()) == other.id_);
        }
        else
        {
            // other.deploymentType_ == DeploymentType::SOMEIP
            return (idString_ == std::to_string(other.id_));
        }
    }
    // The other instanceId was constructed via string and this one via (Start-)FindService
    else if (other.deploymentType_ == DeploymentType::UNKNOWN)
    {
        if (deploymentType_ == DeploymentType::IPC)
        {
            return (HashFnv1a32(other.idString_.data()) == id_);
        }
        else
        {
            // deploymentType_ == DeploymentType::SOMEIP
            return (other.idString_ == std::to_string(id_));
        }
    }
    // Both deployment types are known and different
    else
    {
        return false;
    }
}

bool InstanceIdentifier::operator!=(const InstanceIdentifier& other) const
{
    return (!(*this == other));
}

bool InstanceIdentifier::operator<(const InstanceIdentifier& other) const
{
    using ::com::utils::HashFnv1a32;
    if (deploymentType_ == other.deploymentType_)
    {
        if (deploymentType_ == DeploymentType::UNKNOWN)
        {
            // Both instanceIds were constructed via string
            return (idString_ < other.idString_);
        }
        // Both instanceIds were constructed via (Start-)FindService
        else
        {
            return (id_ < other.id_);
        }
    }
    // Deployment types are different, we can't safely use heuristics to "guess" the type of UNKNOWN.
    else
    {
        return (deploymentType_ < other.deploymentType_);
    }
}

InstanceIdentifier::operator std::string() const
{
    return idString_;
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
        return ara::core::Result<InstanceIdentifier>::FromError(
            MakeErrorCode(ara::com::ComErrc::kInvalidInstanceIdentifierString));
    }
    catch (...)
    {
        // - catch std::length_error in case a User passes a String which is longer then MAX_SIZE() =
        // 4611686018427387903 for 64bit Linux.
        // - catch std::out_of_range in case of any other std::string related exceptions like non possible alloc.
        return ara::core::Result<InstanceIdentifier>::FromError(
            MakeErrorCode(ara::com::ComErrc::kCommunicationStackError));
    }
}

bool InstanceIdentifier::check(ara::core::StringView instanceIdentifierString)
{
    bool result = false;

    if (!instanceIdentifierString.empty())
    {
        return true;
    }
    return result;
}

} // namespace com
} // namespace ara

namespace com
{
void SetDeploymentType(ara::com::InstanceIdentifier& instanceIdentifier, ara::com::DeploymentType deploymentType)
{
    if (deploymentType == ara::com::DeploymentType::UNKNOWN)
    {
        // Set the type, do not adjust any ids or strings
        instanceIdentifier.deploymentType_ = deploymentType;
        return;
    }
    // Only adjust if current deployment type is unknown.
    if (ara::com::DeploymentType::UNKNOWN == instanceIdentifier.deploymentType_)
    {
        if (instanceIdentifier.idString_ == ara::com::AnyStringID)
        {
            // AnyStringID translates to special internal ID.
            instanceIdentifier.id_ = 0xFFFFFFFFU;
        }
        else
        {
            switch (deploymentType)
            {
            case ara::com::DeploymentType::IPC:
                instanceIdentifier.id_ = ::com::utils::HashFnv1a32(instanceIdentifier.idString_.data());
                instanceIdentifier.idString_.insert(0UL, "[IPC]");
                break;
            case ara::com::DeploymentType::SOME_IP:
                if (instanceIdentifier.idString_.find_first_not_of("0123456789") == std::string::npos)
                {
                    instanceIdentifier.id_ = static_cast<uint32_t>(std::stoul(instanceIdentifier.idString_.data()));
                    instanceIdentifier.idString_.insert(0UL, "[SOMEIP]");
                }
                else
                {
                    // TODO Make this function have a return value once a real serialized format is used.
                    instanceIdentifier.idString_.insert(0UL, "[SOMEIP]ERR_InvalidInputString: ");
                }
                break;
            case ara::com::DeploymentType::UNKNOWN:
            default:
                break;
            }
        }
        instanceIdentifier.deploymentType_ = deploymentType;
    }
}

auto CreateInstanceIdentifier(ara::com::DeploymentType deploymentType, uint32_t instanceId) -> ara::com::InstanceIdentifier
{
    return ara::com::InstanceIdentifier{instanceId, deploymentType};
}
} // namespace com
