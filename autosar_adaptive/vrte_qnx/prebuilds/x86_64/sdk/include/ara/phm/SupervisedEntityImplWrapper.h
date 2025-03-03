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

#ifndef ARA_PHM_SUPERVISEDENTITYIMPLWRAPPER_H_
#define ARA_PHM_SUPERVISEDENTITYIMPLWRAPPER_H_

#include <ara/core/instance_specifier.h>

#include <cstdint>
#include <memory>

namespace ara
{
namespace phm
{

/// @brief Represents a Checkpoint
using Checkpoint = std::uint32_t;

/// @brief Forward Declaration for them Implementation class for SupervisedEntity
class SupervisedEntityImpl;

/// @brief Forward declaration of enumeration of local supervision status
enum class LocalSupervisionStatus : std::uint32_t;

/// @brief Wrapper of implementation class for ara::phm::SupervisedEntity class
///        This class is just a wrapper and forwards the calls from ara::phm::SupervisedEntity class
///        to the actual implementation class, i.e., ara::phm::SupervisedEntityImpl
class SupervisedEntityImplWrapper
{
public:
    /// @brief Non-parametric constructor is not supported
    SupervisedEntityImplWrapper() = delete;

    /// @brief Constructor of SupervisedEntityImplWrapper class
    /// @param [in] f_instanceSpecifier_r  Instance specifier object with the metamodel path of
    ///                                    the supervised entity
    /// @throws std::runtime_error in case of an error loading the process-specific configuration
    /// @throws std::bad_alloc in case of insufficient memory
    explicit SupervisedEntityImplWrapper(const ara::core::InstanceSpecifier& f_instanceSpecifier_r) noexcept(false);

    /// @brief The copy constructor for SupervisedEntityImplWrapper is not supported.
    SupervisedEntityImplWrapper(const SupervisedEntityImplWrapper&) = delete;

    /* RULECHECKER_comment(0, 6, check_incomplete_data_member_construction, "Default constructor is not provided\
       the member initializer", false) */
    /// @brief Default move constructor for SupervisedEntityImplWrapper
    /// @param [in,out] SupervisedEntityImplWrapper&&  rvalue reference of the SupervisedEntityImplWrapper object
    ///                                                which shall be moved
    SupervisedEntityImplWrapper(SupervisedEntityImplWrapper&&) noexcept = default;

    /// @brief The copy assignment operator for SupervisedEntityImplWrapper is not supported.
    SupervisedEntityImplWrapper& operator=(const SupervisedEntityImplWrapper&) & = delete;

    /// @brief Default move assignment operator for SupervisedEntityImplWrapper
    /// @param [in,out] SupervisedEntityImplWrapper&&  rvalue reference of the SupervisedEntityImplWrapper object
    ///                                                which shall be moved
    /// @return Reference of the moved SupervisedEntityImplWrapper object
    SupervisedEntityImplWrapper& operator=(SupervisedEntityImplWrapper&&) & noexcept = default;

    /// @brief Destructor of the class
    virtual ~SupervisedEntityImplWrapper() noexcept(true);

    /// @brief Reports an occurrence of a Checkpoint
    /// @param [in] f_checkpointId   Checkpoint identifier.
    void ReportCheckpoint(ara::phm::Checkpoint f_checkpointId) const noexcept(true);

private:
    /// @brief Unique pointer to the implementation class of SupervisedEntity
    std::unique_ptr<SupervisedEntityImpl> supervisedEntityImplPtr;
};

}  // namespace phm
}  // namespace ara

#endif
