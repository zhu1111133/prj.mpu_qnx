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

#ifndef FLATCFGFACTORY_HPP_INCLUDED
#define FLATCFGFACTORY_HPP_INCLUDED

#include <memory>

#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "bosch/vrte/saf/factory/IPhmFactory.hpp"
#include "bosch/vrte/saf/factory/MachineConfigFactory.hpp"
#include "bosch/vrte/saf/ifexm/ProcessStateReader.hpp"
#include "flatc/phm_flatcfg_generated.h"
#include "flatcfg/flatcfg.h"
#include "xaap/exm/psc/IProcessDataBaseClient.hpp"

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
    /// @param [in] f_bufferConfig Buffer configuration used for constructing supervisions
    explicit FlatCfgFactory(factory::MachineConfigFactory::SupervisionBufferConfig f_bufferConfig);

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
    bool createSupervisedEntityIfIpcs(ara::core::Vector<ipc::SharedMemory>& f_interfaceIpcs_r) override;

    /// Refer to the description of the base class (IPhmFactory)
    bool createSupervisedEntityIf(ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r,
                                  const ara::core::Vector<ipc::SharedMemory>& f_interfaceIpcs_r,
                                  ara::core::Vector<ifexm::ProcessState>& f_processStates_r) override;

    /// Refer to the description of the base class (IPhmFactory)
    bool createSupervisionCheckpoints(ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r,
                                      ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r) override;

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
    /// @brief Attach checkpoint to Interface
    /// @details Searches a vector of Supervised Entity Interfaces for a given interface path
    /// and attaches the checkpoint
    /// @param [in] f_checkpoint_r      Checkpoint which is attached to an interface
    /// @param [in] f_pathInterface_r   Required interface path for checkpoint
    /// @param [inout] f_interfaces_r   Vector of Supervised Entity Interfaces
    /// @return                         Attaching success (true), otherwise failed (false)
    static bool attachCheckpointToInterface(ifappl::CheckpointObserver& f_checkpoint_r,
                                            const ara::core::String& f_pathInterface_r,
                                            ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r);

    /// @brief Read the configuration of recovery notification and create notification worker
    /// @details Read the configuration of recovery notification and create notification worker and place it in
    /// notification vector
    /// @param [inout] f_notification_r           Vector for notification worker
    /// @param [in] f_recoveryNotificationData_r  FlatBuffer data for recovery notification
    /// @return                                   successful creation of notification (true), failed creation (false)
    bool createNotification(ara::core::Vector<recovery::Notification>& f_notification_r,
                            const PHMFlatBuffer::RecoveryNotification& f_recoveryNotificationData_r) const;

    /// @brief The buffer configuration for constructing supervision objects
    const factory::MachineConfigFactory::SupervisionBufferConfig bufferConfig;

    /// @brief Process database client for software cluster
    xaap::exm::psc::IProcessDataBaseClient processDataBase;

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
