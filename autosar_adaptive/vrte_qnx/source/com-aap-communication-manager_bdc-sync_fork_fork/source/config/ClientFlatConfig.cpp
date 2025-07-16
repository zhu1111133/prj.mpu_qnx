//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#include "config/ClientFlatConfig.hpp"

#include "ara/core/result.h"
#include "flatcfg/flatcfg.h"
#include "pipc/sd/Runtime.hpp"

namespace com
{
namespace config
{
ClientFlatConfig::ClientFlatConfig() : logger_(com::utils::Logger::GetInstance())
{
    loadCfg();
}

ClientFlatConfig& ClientFlatConfig::GetInstance()
{
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true) */
    // clang-format on
    static ClientFlatConfig instance;
    return instance;
}

void ClientFlatConfig::loadCfg()
{
    flatcfg::FlatCfg comFlatCfg(flatbuffers::vrte::COMCLIENT{});

    Result<Vector<String>> listSwClusters{comFlatCfg.getSwClusterList()};

    if (!listSwClusters)
    {
        logger_.LogWarn() << "Could not get cluster list!";
        return;
    }

    if (listSwClusters.Value().empty())
    {
        logger_.LogWarn() << "Cluster list is empty!";
        return;
    }

    String swClusterToLoad{listSwClusters.Value()[0UL]};
    Result<std::shared_ptr<void>> configResult{comFlatCfg.load(swClusterToLoad)};

    bufferData = configResult.Value();
    comFb      = COMCLIENTFlatBuffer::GetCOMCLIENTEcuCfg(bufferData.get());
    if (comFb)
    {
        pipc::sd::Runtime::GetInstance().setConnectionThreadPoolSize(comFb->threadPoolSize());
        printInstances(comFb->providedSomeipInstances());
        printInstances(comFb->requiredSomeipInstances());
        printInstances(comFb->providedIpcInstances());
        printInstances(comFb->requiredIpcInstances());
    }
}

ara::core::Result<ara::com::InstanceIdentifierContainer> ClientFlatConfig::ResolveInstanceIDs(
    ara::core::InstanceSpecifier modelName)
{
    if (!comFb || !comFb->instanceSpecifiers())
    {
        return ara::core::Result<ara::com::InstanceIdentifierContainer>::FromError(
            ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
    }

    ara::com::InstanceIdentifierContainer instanceContainer;
    for (const auto& entry : *comFb->instanceSpecifiers())
    {
        auto entryName{entry->name()};
        if ((entryName != nullptr) && (entryName->str() == modelName.ToString().data()))
        {
            if (entry->deploymentType() == COMCLIENTFlatBuffer::DeploymentType::SOMEIP)
            {
                instanceContainer.push_back(SomeipInstanceIdentifier(entry->instanceId(), entry->serviceId()));
            }
            else
            {
                instanceContainer.push_back(IpcInstanceIdentifier(entry->instanceId(), entry->serviceId()));
            }
        }
    }

    if (instanceContainer.empty())
    {
        return ara::core::Result<ara::com::InstanceIdentifierContainer>::FromError(
            ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
    }

    return ara::core::Result<ara::com::InstanceIdentifierContainer>::FromValue(std::move(instanceContainer));
}

} // namespace config
} // namespace com

namespace ara
{
namespace com
{
namespace runtime
{
ara::core::Result<ara::com::InstanceIdentifierContainer> ResolveInstanceIDs(ara::core::InstanceSpecifier modelName)
{
    return ::com::config::ClientFlatConfig::GetInstance().ResolveInstanceIDs(modelName);
}
} // namespace runtime
} // namespace com
} // namespace ara
