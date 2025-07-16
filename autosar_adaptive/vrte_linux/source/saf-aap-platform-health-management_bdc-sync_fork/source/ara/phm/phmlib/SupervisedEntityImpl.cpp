//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "ara/phm/phmlib/SupervisedEntityImpl.h"

#include <cstring>

#include "bosch/vrte/saf/logging/Logging_ISafetyLogger.hpp"
#include "flatc/phm_flatcfg_generated.h"
#include "flatcfg/flatcfg.h"

namespace ara
{
namespace phm
{

SupervisedEntityImpl::SupervisedEntityImpl(const ara::core::InstanceSpecifier& f_instanceSpecifier_r) noexcept(false) :
    supervisedEntityInterfaceAppPtr(),
    supervisedEntitySharedMemoryPtr(),
    k_instanceSpecifierPath(f_instanceSpecifier_r.ToString().data())
{
    connectToPhmDaemon();
}

SupervisedEntityImpl::~SupervisedEntityImpl() noexcept(true)
{
    supervisedEntitySharedMemoryPtr.reset();
    supervisedEntityInterfaceAppPtr.reset();
}

void SupervisedEntityImpl::ReportCheckpoint(ara::phm::Checkpoint f_checkpointId) const noexcept(true)
{
    if (supervisedEntityInterfaceAppPtr.get() != nullptr)
    {
        bool reportCheckpointSuccess{false};
        reportCheckpointSuccess = supervisedEntityInterfaceAppPtr->reportCheckpoint(f_checkpointId);
        (void)reportCheckpointSuccess;
    }
}

/* RULECHECKER_comment(0, 100, check_max_control_nesting_depth, "Currently a control depth of 6 is found which is\
 is needed for proper input validation", true_no_defect) */
void SupervisedEntityImpl::connectToPhmDaemon(void) noexcept(false)
{
    const bosch::vrte::saf::logging::ISafetyLogger& logger_r{bosch::vrte::saf::logging::ISafetyLogger::getInstance(
        bosch::vrte::saf::logging::ELoggerName::softwareWatchdog)};
    ara::core::String messageFooter{", for the SupervisedEntity (" + k_instanceSpecifierPath + ") "};
    auto warningMessage = "Connection to PHM daemon failed" + messageFooter;

    auto supEntityIpcPath = getIpcPath();

    if (!supEntityIpcPath.empty())
    {
        uint32_t sizeOfSharedMemory{bosch::vrte::saf::ifappl::SupervisedEntityIfAppl::calculateSizeOfDataExchange(
            bosch::vrte::saf::ifappl::k_maxCheckpointBufferElements)};

        supervisedEntitySharedMemoryPtr = std::make_unique<bosch::vrte::saf::ipc::SharedMemory>(
            bosch::vrte::saf::ipc::SharedMemory(supEntityIpcPath.c_str(), sizeOfSharedMemory));

        if (supervisedEntitySharedMemoryPtr->connectReadWrite())
        {
            /* RULECHECKER_comment(0, 7, check_cast_pointer_void, "As getPointer returns void pointer\
               type casting is required", true_no_defect) */
            bosch::vrte::saf::ifappl::SupervisedEntityHeader* sharedData_p =
                static_cast<bosch::vrte::saf::ifappl::SupervisedEntityHeader*>(
                    supervisedEntitySharedMemoryPtr->getPointer());
            if (sharedData_p != nullptr)
            {
                supervisedEntityInterfaceAppPtr = std::make_unique<bosch::vrte::saf::ifappl::SupervisedEntityIfAppl>(
                    bosch::vrte::saf::ifappl::SupervisedEntityIfAppl(sharedData_p));
            }
            else
            {
                logger_r.logMessage(bosch::vrte::saf::logging::ELogType::warning, warningMessage);
                auto debugMessage = "Connection to the IPC channel " + supEntityIpcPath +
                                    " failed as the pointer to shared memory is invalid" + messageFooter;
                logger_r.logMessage(bosch::vrte::saf::logging::ELogType::debug, debugMessage);
            }
        }
        else
        {
            logger_r.logMessage(bosch::vrte::saf::logging::ELogType::warning, warningMessage);
            auto debugMessage = "Connection to the IPC channel " + supEntityIpcPath + " failed with error " +
                                strerror(errno) + messageFooter;
            logger_r.logMessage(bosch::vrte::saf::logging::ELogType::debug, debugMessage);
        }
    }
    else
    {
        logger_r.logMessage(bosch::vrte::saf::logging::ELogType::warning, warningMessage);
        auto debugMessage = "Path of IPC channel could not be determined" + messageFooter;
        logger_r.logMessage(bosch::vrte::saf::logging::ELogType::debug, debugMessage);
    }
}

ara::core::String SupervisedEntityImpl::getIpcPath(void) noexcept(false)
{
    ara::core::String supEntityIpcPath;
    bool isSuccess;
    ara::core::String ifPath;

    isSuccess = readConfig(ifPath);
    if (isSuccess)
    {
        /// @todo Ideally FlatBuffers configuration should include the interface path with already attached "/" prefix
        supEntityIpcPath = "/" + ifPath;
    }
    else
    {
        bosch::vrte::saf::logging::ISafetyLogger& logger_r{bosch::vrte::saf::logging::ISafetyLogger::getInstance(
            bosch::vrte::saf::logging::ELoggerName::softwareWatchdog)};
        ara::core::String messageFooter{", for the SupervisedEntity (" + k_instanceSpecifierPath + ") "};

        auto debugMessage =
            "The interface configuration data either could not be read or could not be found" + messageFooter;
        logger_r.logMessage(bosch::vrte::saf::logging::ELogType::debug, debugMessage);
    }
    return supEntityIpcPath;
}

bool SupervisedEntityImpl::readConfig(ara::core::String& f_returnIfPath_r) const noexcept(true)
{
    const PHMFlatBuffer::PHMEcuCfg* ecuCfg_p = nullptr;
    flatcfg::FlatCfg flatCfg(flatbuffers::vrte::PHM{});
    std::shared_ptr<void> loadedBuffer_p;
    ara::core::Result<ara::core::Vector<ara::core::String>> swClusters = flatCfg.getSwClusterList();
    bool isOk = false;

    if (swClusters.HasValue())
    {
        // Only 1 Software Cluster needs to be found, as the process should only have access to 1
        // PHM process specific configuration.
        // If more than 1 Software Cluster is found the loaded configuration is ambigious and might
        // include a configuration for another process, which can use the same instance specifier.
        // This can lead to wrong interface pathes, therefore =! 1 is treated as error!

        if (1U == swClusters.Value().size())
        {
            // Here: The SW cluster configuration contains only one SW cluster as expected by the
            //       PHM library

            // NOTE: No out-of-bounds access possible because it was checked before!
            ara::core::Result<std::shared_ptr<void>> swclusterLoaded = flatCfg.load(swClusters.Value()[0U]);
            if (swclusterLoaded.HasValue())
            {
                loadedBuffer_p = swclusterLoaded.Value();

                // Here: The SW cluster configuration has been loaded successfully
                ecuCfg_p = PHMFlatBuffer::GetPHMEcuCfg(loadedBuffer_p.get());
            }
        }
    }
    if (nullptr != ecuCfg_p)
    {
        // Here: Access to the FlatBuffers configuration has been setup successfully
        if (nullptr != ecuCfg_p->PhmSupervisedEntityInterface())
        {
            // Here: The FlatBuffers configuration include a PhmSupervisedEntityInterface container

            // Iterate over the PhmSupervisedEntityInterface nodes in the container
            for (auto element_p : *(ecuCfg_p->PhmSupervisedEntityInterface()))
            {
                // Check if the instance specifier of the PhmSupervisedEntityInterface node is the same as the instance
                // specifier of the SupervisedEntityInterface instance
                // NOTE: Tooling ensures that element_p->instanceSpecifier() is a valid pointer -> no check necessary!

                if (0 == k_instanceSpecifierPath.compare(element_p->instanceSpecifier()->c_str()))

                {
                    // Here: Instance specifiers are equal

                    // NOTE: Tooling ensures that element_p->interfacePath() is a valid pointer -> no check necessary!

                    f_returnIfPath_r = element_p->interfacePath()->c_str();

                    isOk = true;
                    // Only expect one element with the given instance specifier -> break loop immediately
                    break;
                }
            }
        }
    }
    return isOk;
}

}  // namespace phm
}  // namespace ara
