//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#ifndef ARA_PHM_SUPERVISED_ENTITY_H_
#define ARA_PHM_SUPERVISED_ENTITY_H_

#include <ara/core/core_error_domain.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>

#include <cstdint>
#include <memory>
#include <type_traits>
#include <utility>

#include "ara/phm/SupervisedEntityImplWrapper.h"

namespace ara
{
namespace phm
{

/// @brief Enumeration of local supervision status
/// @par **Uptrace** [SWS_PHM_01136]
enum class LocalSupervisionStatus : std::uint32_t
{
    /// @brief Supervision is active and no failure is present.
    kOK = 0U,
    /// @brief A failure was detected but still within tolerance/debouncing.
    kFailed = 1U,
    /// @brief A failure was detected and qualified.
    kExpired = 2U,
    /// @brief Supervision is not active.
    kDeactivated = 4U
};

/// @brief Enumeration of global supervision status
/// @par **Uptrace** [SWS_PHM_01137]
enum class GlobalSupervisionStatus : std::uint32_t
{
    /// @brief All relevant local supervisions are in status KOK or KDeactivated.
    kOK = 0U,
    /// @brief At least one local supervision is in status kFailed but none in status KExpired.
    kFailed = 1U,
    /// @brief At least one local supervision is in status kExpired but the number of
    ///        Supervision Cycles since reaching kExpired has not exceeded the tolerance.
    kExpired = 2U,
    /// @brief At least one local supervision is in status kExpired and the number of
    ///        Supervision Cycles since reaching kExpired has exceeded the tolerance.
    kStopped = 3U,
    /// @brief Supervision is not active.
    kDeactivated = 4U
};

/// @brief SupervisedEntity Class
/// @par **Uptrace** [SWS_PHM_01132]
template <typename EnumT>
class SupervisedEntity
{
public:
    /// @brief Creation of a SupervisedEntity.
    /// @par **Uptrace** [SWS_PHM_01123]
    /// @param [in] instance  Instance specifier of the supervised entity
    /* RULECHECKER_comment(0, 11, check_unique_ptr_construction, "supervisedEntityImplWrapperPtr uses unique pointer\
       as type-casting to void pointer from make_unique is not possible", true_no_defect) */
    explicit SupervisedEntity(const ara::core::InstanceSpecifier& instance) :
        supervisedEntityImplWrapperPtr(
            std::unique_ptr<SupervisedEntityImplWrapper>(new (std::nothrow) SupervisedEntityImplWrapper(instance)))
    {
        if (supervisedEntityImplWrapperPtr.get() == nullptr)
        {
            /// @todo Log the event using a logger method which doesn't depend on the "new" operator
        }
    }

    /// @brief The copy constructor for SupervisedEntity shall not be used.
    /// @par **Uptrace** [SWS_PHM_01212]
    SupervisedEntity(const SupervisedEntity& se) = delete;

    /// @brief Move constructor for SupervisedEntity
    /// @par **Uptrace** [SWS_PHM_01214]
    /// @param [in,out] se  The SupervisedEntity object to be moved
    SupervisedEntity(SupervisedEntity&& se) noexcept :
        supervisedEntityImplWrapperPtr(std::move(se.supervisedEntityImplWrapperPtr))
    {
    }

    /// @brief The copy assignment operator for SupervisedEntity shall not be used.
    /// @par **Uptrace** [SWS_PHM_01213]
    SupervisedEntity& operator=(const SupervisedEntity& se) = delete;

    /// @brief Move assignment operator for SupervisedEntity
    /// @par **Uptrace** [SWS_PHM_01215]
    /// @param [in,out] se  The SupervisedEntity object to be moved
    /// @return The moved SupervisedEntity object
    SupervisedEntity& operator=(SupervisedEntity&& se) noexcept
    {
        if (this != &se)
        {
            if (supervisedEntityImplWrapperPtr.get() != nullptr)
            {
                supervisedEntityImplWrapperPtr.reset(nullptr);
            }

            supervisedEntityImplWrapperPtr = std::move(se.supervisedEntityImplWrapperPtr);
        }

        return *this;
    }

    /// @brief Destructor of a SupervisedEntity
    /// @par **Uptrace** [SWS_PHM_01211]
    virtual ~SupervisedEntity() noexcept
    {
    }

    /// @brief Reports an occurrence of a Checkpoint
    /// @par **Uptrace** [SWS_PHM_01127]
    /// @param [in] checkpointId  Checkpoint identifier.
    /// @remark Thread safety:
    /// Report Checkpoint is NOT thread safe.
    /// In case a SupervisedEntity is shared between threads or in case two SupervisedEntity's are constructed
    /// with the same instance specifier in different threads a common lock before calling ReportCheckpoint is required.
    void ReportCheckpoint(EnumT checkpointId) const noexcept
    {
        if (supervisedEntityImplWrapperPtr.get() != nullptr)
        {
            supervisedEntityImplWrapperPtr->ReportCheckpoint(static_cast<ara::phm::Checkpoint>(checkpointId));
        }
    }

private:
    /// @brief Unique pointer to the wrapper of implementation class of SupervisedEntity
    std::unique_ptr<SupervisedEntityImplWrapper> supervisedEntityImplWrapperPtr;

    /// @brief Assert if SupervisedEntity class is constructed with an enumeration type
    /// @par **Uptrace** [SWS_PHM_01132]
    static_assert(std::is_enum<EnumT>::value,
                  "SupervisedEntity class must be constructed with template type "
                  "which is an enumeration class!");

    /// @brief Underlying data type of the used template argument
    using underlyingCheckpointIdType = typename std::underlying_type<EnumT>::type;

    /// @brief Assert if enumeration used during the construction of SupervisedEntity class
    ///        is of the type std::uint32_t
    /// @par **Uptrace** [SWS_PHM_00424]
    static_assert(std::is_same<underlyingCheckpointIdType, ara::phm::Checkpoint>::value,
                  "The enumeration class used during the construction of SupervisedEntity class must be of "
                  "type 'std::uint32_t'!");
};

}  // namespace phm
}  // namespace ara
#endif
