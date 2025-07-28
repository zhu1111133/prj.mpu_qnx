//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         mock/vrte_if/ara/com/mock_instance_specifier.hpp
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef ARA_CORE_INSTANCE_SPECIFIER_H_
#define ARA_CORE_INSTANCE_SPECIFIER_H_

#include "ara/core/string.h"
#include "ara/core/string_view.h"

namespace ara {
namespace core {

class InstanceSpecifier
{
public:
    InstanceSpecifier(StringView) {}
    ~InstanceSpecifier() = default;
    StringView ToString() const noexcept { return StringView{""}; }
};
}  // namespace core
}  // namespace ara

#endif /* ARA_CORE_INSTANCE_SPECIFIER_H_ */
