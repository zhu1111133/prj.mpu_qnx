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
/// @file      SupervisedEntityImplWrapper.h
/// @brief     dummy SupervisedEntityImplWrapper implementation
/// @copyright DENSO Corporation 2024
/// @author    Hiroki Seki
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

using Checkpoint = std::uint32_t;

class SupervisedEntityImpl;

enum class LocalSupervisionStatus : std::uint32_t;

class SupervisedEntityImplWrapper
{
public:
    SupervisedEntityImplWrapper() = delete;

    explicit SupervisedEntityImplWrapper(const ara::core::InstanceSpecifier& f_instanceSpecifier_r) noexcept(true);

    SupervisedEntityImplWrapper(const SupervisedEntityImplWrapper&) = delete;

    SupervisedEntityImplWrapper(SupervisedEntityImplWrapper&&) noexcept = default;

    SupervisedEntityImplWrapper& operator=(const SupervisedEntityImplWrapper&) & = delete;

    SupervisedEntityImplWrapper& operator=(SupervisedEntityImplWrapper&&) & noexcept = default;

    virtual ~SupervisedEntityImplWrapper() noexcept(true);

    void ReportCheckpoint(ara::phm::Checkpoint f_checkpointId) const noexcept(true);

};

}  // namespace phm
}  // namespace ara

#endif

