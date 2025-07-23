//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef ARA_PHM_SUPERVISED_ENTITY_H_
#define ARA_PHM_SUPERVISED_ENTITY_H_

#include <ara/core/instance_specifier.h>

namespace ara
{
namespace phm
{

/// @brief SupervisedEntity Class dummy
template <typename EnumT>
class SupervisedEntity
{
public:
    SupervisedEntity(const ara::core::InstanceSpecifier& instance) noexcept(false);

    void ReportCheckpoint(EnumT checkpointId) const noexcept;

};

}  // namespace phm
}  // namespace ara
#endif
