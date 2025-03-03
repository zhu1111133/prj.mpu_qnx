// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      supervised_entity.h
/// @brief     dummy supervised_entity implementation
/// @copyright DENSO Corporation 2024
/// @author    Hiroki Seki
//=============================================================================

#ifndef ARA_PHM_SUPERVISED_ENTITY_H_
#define ARA_PHM_SUPERVISED_ENTITY_H_

#include <ara/core/core_error_domain.h>
#include <ara/core/instance_specifier.h>

#include <cstdint>
#include <memory>
#include <type_traits>
#include <utility>

#include "ara/phm/SupervisedEntityImplWrapper.h"

namespace ara
{
namespace phm
{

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

template <typename EnumT>
class SupervisedEntity
{
public:
    explicit SupervisedEntity(const ara::core::InstanceSpecifier& instance) noexcept(true) :
        supervisedEntityImplWrapperPtr(std::make_unique<SupervisedEntityImplWrapper>(instance))
    {
    }

    SupervisedEntity(const SupervisedEntity& se) = delete;

    SupervisedEntity(SupervisedEntity&& se) noexcept :
        supervisedEntityImplWrapperPtr(std::move(se.supervisedEntityImplWrapperPtr))
    {
    }

    SupervisedEntity& operator=(const SupervisedEntity& se) = delete;

    SupervisedEntity& operator=(SupervisedEntity&& se) noexcept
    {
        if (this != &se)
        {
            supervisedEntityImplWrapperPtr.reset(nullptr);
            supervisedEntityImplWrapperPtr = std::move(se.supervisedEntityImplWrapperPtr);
        }

        return *this;
    }

    virtual ~SupervisedEntity() noexcept
    {
    }

    void ReportCheckpoint(EnumT checkpointId) const noexcept
    {
        if (supervisedEntityImplWrapperPtr.get() != nullptr)
        {
            supervisedEntityImplWrapperPtr->ReportCheckpoint(static_cast<ara::phm::Checkpoint>(checkpointId));
        }
    }

private:
    std::unique_ptr<SupervisedEntityImplWrapper> supervisedEntityImplWrapperPtr;

    static_assert(std::is_enum<EnumT>::value,
                  "SupervisedEntity class must be constructed with template type "
                  "which is an enumeration class!");

    using underlyingCheckpointIdType = typename std::underlying_type<EnumT>::type;

    static_assert(std::is_same<underlyingCheckpointIdType, ara::phm::Checkpoint>::value,
                  "The enumeration class used during the construction of SupervisedEntity class must be of "
                  "type 'std::uint32_t'!");
};

}  // namespace phm
}  // namespace ara
#endif

