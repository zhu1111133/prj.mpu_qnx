//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#ifndef ARA_PHM_SUPERVISEDENTITYIMPL_H_
#define ARA_PHM_SUPERVISEDENTITYIMPL_H_

#include <memory>

#include "ara/core/instance_specifier.h"
#include "ara/core/string.h"
#include "ara/phm/SupervisedEntityImplWrapper.h"
#include "ara/phm/supervised_entity.h"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfAppl.hpp"
#include "bosch/vrte/saf/ipc/Ipc_SharedMemory.hpp"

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
    /// @brief Non-parametric constructor is not supported
    SupervisedEntityImpl() = delete;

    /// @brief Constructor of SupervisedEntityImpl class
    /// @param [in] f_instanceSpecifier_r  Instance specifier object with the metamodel path of
    ///                                    the supervised entity
    explicit SupervisedEntityImpl(const ara::core::InstanceSpecifier& f_instanceSpecifier_r) noexcept(false);

    /// @brief The copy constructor for SupervisedEntityImpl is not supported.
    SupervisedEntityImpl(const SupervisedEntityImpl&) = delete;

    /// @brief The move constructor for SupervisedEntityImpl is not supported.
    /* RULECHECKER_comment(0, 7, check_min_instructions, "Default constructor is not provided\
       a function body", true_no_defect) */
    /* RULECHECKER_comment(0, 5, check_incomplete_data_member_construction, "Default constructor is not provided\
       the member initializer", false) */
    /* RULECHECKER_comment(0, 46, check_copy_in_move_constructor, "The default move constructor invokes parameterised\
       constructor internally. This invokes ara::core::String copy construction", true_no_defect) */
    SupervisedEntityImpl(SupervisedEntityImpl&&) = default;

    /// @brief The copy assignment operator for SupervisedEntityImpl is not supported.
    SupervisedEntityImpl& operator=(const SupervisedEntityImpl&) & = delete;

    /// @brief The move assignment operator for SupervisedEntityImpl is not supported.
    SupervisedEntityImpl& operator=(SupervisedEntityImpl&&) & noexcept = delete;

    /// @brief Destructor of the class
    virtual ~SupervisedEntityImpl() noexcept(true);

    /// @brief Reports an occurrence of a Checkpoint
    /// @param [in] f_checkpointId   Checkpoint identifier.
    void ReportCheckpoint(ara::phm::Checkpoint f_checkpointId) const noexcept(true);

private:
    /// @brief Connect the application process with PHM daemon using IPC
    void connectToPhmDaemon(void) noexcept(false);

    /// @brief Get the path to the IPC for the supervised entity instance identified by the passed
    /// instance specifier.
    /// @return A String object, containing either empty string or containing the IPC path of the connected
    /// supervised entity instance (Empty string : If there are some errors in determining
    /// the IPC path, valid IPC path otherwise)
    ara::core::String getIpcPath(void) noexcept(false);

    /// @brief Read the Supervised Entity Interface related configurations from FlatCfg
    /// @param [out] f_returnIfPath_r  Configured Supervised Entity interface path if the configuration is valid.
    ///                                If configuration is invalid the value has undefined content.
    /// @return Boolean indication if the Supervised Entity configuration is valid and could be successfully retrieved
    /// form the configuration file.
    /// (true: reading was successful and read data are valid, false: otherwise)
    bool readConfig(ara::core::String& f_returnIfPath_r) const noexcept(true);

    /// @brief Unique pointer to the SupervisedEntityIfAppl class
    std::unique_ptr<bosch::vrte::saf::ifappl::SupervisedEntityIfAppl> supervisedEntityInterfaceAppPtr;

    /// @brief Unique pointer to the IPC - SharedMemory class
    std::unique_ptr<bosch::vrte::saf::ipc::SharedMemory> supervisedEntitySharedMemoryPtr;

    /// @brief Instance specifier path of the supervised entity instance
    const ara::core::String k_instanceSpecifierPath;
};

}  // namespace phm
}  // namespace ara

#endif
