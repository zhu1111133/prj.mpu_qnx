//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
/// \copyright (c) 2020-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//-------------------------------------------------------------------------------------

#ifndef ARA_PHM_SUPERVISEDENTITYIMPL_H_
#define ARA_PHM_SUPERVISEDENTITYIMPL_H_

#include <memory>
#include <utility>

#include "ara/core/instance_specifier.h"
#include "ara/core/string.h"
#include "ara/phm/SupervisedEntityImplWrapper.h"
#include "ara/phm/supervised_entity.h"
#include "bosch/vrte/saf/ifappl/IfAppl_DataStructures.hpp"
#include "bosch/vrte/saf/ipc/IpcClient.hpp"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"

namespace ara
{
namespace phm
{

/// @brief Implementation class for ara::phm::SupervisedEntity class
///        This class is responsible for establishing the connection between the application and PHM daemon
///        by invoking the calls to PHM class methods and to forward the reported checkpoints from the application
///        to PHM daemon for supervision evaluation
class SupervisedEntityImpl
{
public:
    /// @brief The element that is sent via IPC
    using CheckpointBufferElement = bosch::vrte::saf::ifappl::CheckpointBufferElement;
    /// @brief The IPC Connection type
    using CheckpointIpcClient =
        bosch::vrte::saf::ipc::IpcClient<CheckpointBufferElement,
                                         bosch::vrte::saf::ifappl::k_maxCheckpointBufferElements>;

    /// @brief Non-parametric constructor is not supported
    SupervisedEntityImpl() = delete;

    /// @brief Constructor of SupervisedEntityImpl class
    /// @param [in] f_instanceSpecifier_r  Instance specifier object with the metamodel path of
    ///                                    the supervised entity
    /// @param [in] f_ipcClient            Ipc Connection to PHM daemon
    /// @throws std::runtime_error in case ipc path could not be read from configuration
    /// @throws std::bad_alloc in case of insufficient memory
    explicit SupervisedEntityImpl(
        const ara::core::InstanceSpecifier& f_instanceSpecifier_r,
        std::unique_ptr<CheckpointIpcClient> f_ipcClient = std::make_unique<CheckpointIpcClient>()) noexcept(false);

    /// @brief The copy constructor for SupervisedEntityImpl is not supported.
    SupervisedEntityImpl(const SupervisedEntityImpl&) = delete;

    /// @brief The move constructor for SupervisedEntityImpl is not supported.
    SupervisedEntityImpl(SupervisedEntityImpl&&) = delete;

    /// @brief The copy assignment operator for SupervisedEntityImpl is not supported.
    SupervisedEntityImpl& operator=(const SupervisedEntityImpl&) & = delete;

    /// @brief The move assignment operator for SupervisedEntityImpl is not supported.
    SupervisedEntityImpl& operator=(SupervisedEntityImpl&&) & noexcept = delete;

    /// @brief Destructor of the class
    virtual ~SupervisedEntityImpl() = default;

    /// @brief Reports an occurrence of a Checkpoint
    /// @param [in] f_checkpointId   Checkpoint identifier.
    void ReportCheckpoint(ara::phm::Checkpoint f_checkpointId) const noexcept(true);

private:
    /// @brief Connect the application process with PHM daemon using IPC
    /// @throws std::runtime_error in case ipc path could not be read from configuration
    void connectToPhmDaemon(void) noexcept(false);

    /// @brief Get the path to the IPC for the supervised entity instance identified by the passed
    /// instance specifier.
    /// @return A String object, containing either empty string or containing the IPC path of the connected
    /// supervised entity instance (Empty string : If there are some errors in determining
    /// the IPC path, valid IPC path otherwise)
    /// @throws std::runtime_error in case ipc path could not be read from configuration
    ara::core::String getIpcPath(void) noexcept(false);

    /// @brief Read the Supervised Entity Interface related configurations from FlatCfg
    /// @param [out] f_returnIfPath_r  Configured Supervised Entity interface path if the configuration is valid.
    ///                                If configuration is invalid the value has undefined content.
    /// @return Pair (success/failure, error message). The boolean indicates if the Supervised Entity configuration is
    /// valid and could be successfully retrieved form the configuration file. If false, the second element in the pair
    /// contains a detailed error message). (true: reading was successful and read data are valid, false: otherwise)
    std::pair<bool, ara::core::String> readConfig(ara::core::String& f_returnIfPath_r) const noexcept(false);

    /// @brief Instance specifier path of the supervised entity instance
    const ara::core::String k_instanceSpecifierPath;

    /// @brief IPC Connection to PHM Daemon
    /// Class needs to be mutable to use in "const" reportCheckpoint method
    mutable std::unique_ptr<CheckpointIpcClient> ipcClient;
    /// Logger object
    bosch::vrte::saf::logging::PhmLogger& logger_r;
};

}  // namespace phm
}  // namespace ara

#endif
