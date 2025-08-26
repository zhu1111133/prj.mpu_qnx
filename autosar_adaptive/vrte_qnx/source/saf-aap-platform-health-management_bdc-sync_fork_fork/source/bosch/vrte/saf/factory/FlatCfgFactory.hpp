//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef FLATCFGFACTORY_HPP_INCLUDED
#define FLATCFGFACTORY_HPP_INCLUDED

#include <memory>

#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "bosch/vrte/saf/factory/IPhmFactory.hpp"
#include "bosch/vrte/saf/factory/MachineConfigFactory.hpp"
#include "bosch/vrte/saf/ifexm/ProcessStateReader.hpp"
#include "exm/psc/ProcessDataBaseClient.hpp"
#include "flatc/phm_flatcfg_generated.h"
#include "flatcfg/flatcfg.h"

namespace bosch
{
namespace vrte
{
namespace saf
{

namespace logging
{
class PhmLogger;
}

namespace factory
{

/// @brief PHM Factory for FlatCfg AR21-11 format
/// @details Provides methods to create worker objects depending on a AR21-11 based PHM FlatCfg file
///          and establishes required links between the worker objects automatically.
class FlatCfgFactory : public IPhmFactory
{
public:
    /// @brief Constructor
    /// @param [in] f_bufferConfig_r Buffer configuration used for constructing supervisions
    explicit FlatCfgFactory(const factory::MachineConfigFactory::SupervisionBufferConfig& f_bufferConfig_r);

    /// @brief Destructor
    /* RULECHECKER_comment(0, 5, check_min_instructions, "Default destructor is not provided\
       a function body", true_no_defect) */
    ~FlatCfgFactory() override = default;

    /// @brief No Copy Constructor
    FlatCfgFactory(const FlatCfgFactory&) = delete;
    /// @brief No Copy Assignment
    FlatCfgFactory& operator=(const FlatCfgFactory&) = delete;
    /// @brief No Move Constructor
    FlatCfgFactory(FlatCfgFactory&&) = delete;
    /// @brief No Move Assignment
    FlatCfgFactory& operator=(FlatCfgFactory&&) = delete;

    /// @brief Initialize SW cluster
    /// @param [inout] f_flatCfgPhm_r   FlatCfg configuration for PHM
    /// @param [in] f_nameSwCluster_r   Software Cluster name which for which workers shall be constructed
    /// @return                         Initialization is successful (true), otherwise failure (false)
    bool init(flatcfg::FlatCfg& f_flatCfgPhm_r, const ara::core::String& f_nameSwCluster_r);

    /// @brief Refer to the description of the base class (IPhmFactory)
    bool createProcessStates(ara::core::Vector<ifexm::ProcessState>& f_processStates_r,
                             ifexm::ProcessStateReader& f_processStateReader_r) override;

    /// Refer to the description of the base class (IPhmFactory)
    bool createSupervisedEntityIfIpcs(ara::core::Vector<ifappl::CheckpointIpcServer>& f_interfaceIpcs_r) override;

    /// Refer to the description of the base class (IPhmFactory)
    bool createSupervisedEntityIf(ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r,
                                  ara::core::Vector<ifappl::CheckpointIpcServer>& f_interfaceIpcs_r,
                                  ara::core::Vector<ifexm::ProcessState>& f_processStates_r) override;

    /// Refer to the description of the base class (IPhmFactory)
    bool createSupervisionCheckpoints(ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                      ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r,
                                      ara::core::Vector<ifexm::ProcessState>& f_processStates_r) override;

    /// Refer to the description of the base class (IPhmFactory)
    bool createAliveSupervisions(ara::core::Vector<supervision::Alive>& f_alive_r,
                                 ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                 ara::core::Vector<ifexm::ProcessState>& f_processStates_r) override;

    /// Refer to the description of the base class (IPhmFactory)
    bool createDeadlineSupervisions(ara::core::Vector<supervision::Deadline>& f_deadline_r,
                                    ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                    ara::core::Vector<ifexm::ProcessState>& f_processStates_r) override;

    /// Refer to the description of the base class (IPhmFactory)
    bool createLogicalSupervisions(ara::core::Vector<supervision::Logical>& f_logical_r,
                                   ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                   ara::core::Vector<ifexm::ProcessState>& f_processStates_r) override;

    /// Refer to the description of the base class (IPhmFactory)
    bool createLocalSupervisions(ara::core::Vector<supervision::Local>& f_local_r,
                                 ara::core::Vector<supervision::Alive>& f_alive_r,
                                 ara::core::Vector<supervision::Deadline>& f_deadline_r,
                                 ara::core::Vector<supervision::Logical>& f_logical_r) override;

    /// Refer to the description of the base class (IPhmFactory)
    bool createGlobalSupervisions(ara::core::Vector<supervision::Global>& f_global_r,
                                  ara::core::Vector<supervision::Local>& f_local_r,
                                  ara::core::Vector<ifexm::ProcessState>& f_processStates_r) override;

    /// Refer to the description of the base class (IPhmFactory)
    bool createRecoveryNotifications(ara::core::Vector<recovery::Notification>& f_notification_r,
                                     ara::core::Vector<supervision::Global>& f_global_r) override;

private:
    /// @brief Read the configuration of recovery notification and create notification worker
    /// @details Read the configuration of recovery notification and create notification worker and place it in
    /// notification vector
    /// @param [inout] f_notification_r           Vector for notification worker
    /// @param [in] f_recoveryNotificationData_r  FlatBuffer data for recovery notification
    void createNotification(ara::core::Vector<recovery::Notification>& f_notification_r,
                            const PHMFlatBuffer::RecoveryNotification& f_recoveryNotificationData_r) const
        noexcept(false);

    /// @brief Get the function group state ids based on the function group state asr paths
    /// @param[in] f_fgStatePaths_r The fg state paths from the configuration
    /// @return function group state ids or nullopt in case of an error
    ara::core::Optional<ara::core::Vector<int16_t>> getFunctionGroupStateIds(
        ara::core::Vector<ara::core::String>& f_fgStatePaths_r) noexcept(false);

    /// @brief Get process id based on ASR path of process
    /// @param[in] f_processPath_r  ASR path of process
    /// @return                     process id or nullopt in case of an error
    ara::core::Optional<int16_t> getProcessId(const ara::core::String& f_processPath_r) noexcept(true);

    /// @brief The buffer configuration for constructing supervision objects
    const factory::MachineConfigFactory::SupervisionBufferConfig& bufferConfig_r;

    /// @brief Process database client for software cluster
    exm::psc::ProcessDataBaseClient processDataBase;

    /// Pointer to PHM Flat Buffer for given Software Cluster
    /// Raw pointer is used here because the memory is deallocated by FlatBuffer.
    const PHMFlatBuffer::PHMEcuCfg* flatBuffer_p;

    /// Pointer for loaded Software Cluster
    std::shared_ptr<void> loadBuffer_p;

    /// Logger object for logging messages
    logging::PhmLogger& logger_r;
};

}  // namespace factory
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
