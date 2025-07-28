//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/phm/supervised_entity.h
/// @brief     Stub implementation of SupervisedEntity class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef SUPERVISED_ENTITY_H_INCLUDED
#define SUPERVISED_ENTITY_H_INCLUDED

#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include <ara/core/core_error_domain.h>
#include <cstdint>

#include <gmock/gmock.h>

namespace ara
{
namespace phm
{

/// @brief Represents a Checkpoint
using Checkpoint = std::uint32_t;

/// @brief Enumeration of local supervision status
enum class LocalSupervisionStatus : uint32_t
{
    /// Supervision is not active.
    kDeactivated,
    /// Supervision is active and no failure is present.
    kOK,
    /// A failure was detected but still within tolerance/debouncing.
    kFailed,
    /// A failure was detected and qualified.
    kExpired
};

/// @brief Enumeration of global supervision status
enum class GlobalSupervisionStatus : uint32_t
{
    /// Supervision is not active.
    kDeactivated,
    /// All relevant local supervisions are in status KOK or KDeactivated.
    kOK,
    /// At least one local supervision is in status kFailled but none in status KExpired.
    kFailed,
    /// At least one local supervision is in status kExpired but the number of
    /// Supervision Cycles since reaching kExpired has not exceeded the tolerance.
    kExpired,
    /// At least one local supervision is in status kExpired and the number of
    /// Supervision Cycles since reaching kExpired has exceeded the tolerance.
    kStopped
};

template <typename EnumT> class SupervisedEntityMock
{
public:
    MOCK_METHOD1_T(ReportCheckpoint, void(EnumT checkpointId));
};

extern SupervisedEntityMock<ara::phm::Checkpoint>* supervisedEntityMockPtr;

/// @brief SupervisedEntity Class
template <typename EnumT> class SupervisedEntity
{
public:
    /// @brief Creation of a SupervisedEntity.
    /// @param [in] 'instance':  Instance specifier of the supervised entity
    /// @uptrace{SWS_PHM_01123}
    explicit SupervisedEntity(ara::core::InstanceSpecifier const& /*instance*/){};

    /// @brief Destructor for SupervisedEntity class
    virtual ~SupervisedEntity() = default;

    /// @brief Reports an occurrence of a Checkpoint
    /// @param [in] 'checkpointId'       Checkpoint identifier.
    /// @uptrace{SWS_PHM_01127}
    void ReportCheckpoint(EnumT checkpointId);

private:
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

template <typename EnumT> void SupervisedEntity<EnumT>::ReportCheckpoint(EnumT checkpointId)
{
    if (supervisedEntityMockPtr)
    {
        supervisedEntityMockPtr->ReportCheckpoint(static_cast<ara::phm::Checkpoint>(checkpointId));
    }
}

}  // namespace phm
}  // namespace ara

#endif  // SUPERVISED_ENTITY_H_INCLUDED
