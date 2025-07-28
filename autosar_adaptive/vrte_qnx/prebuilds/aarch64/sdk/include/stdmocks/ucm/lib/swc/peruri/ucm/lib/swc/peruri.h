//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/swc/peruri/ucm/lib/swc/peruri.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_swc

#ifndef UCMS_PLATFORM__UCM_LIB_SWC__PERURI_H_
#define UCMS_PLATFORM__UCM_LIB_SWC__PERURI_H_

#include <iostream>

#include "ucm/mock/sequence.h"

#include "ucm/lib/fun/span.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/string_view.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

class PerUri : virtual protected ucm::mock::Sequence
{
public:
    explicit PerUri() = default;

    explicit PerUri(const fun::string&) noexcept {}

    explicit PerUri(fun::string&&, fun::string&&) noexcept {}

    PerUri(PerUri&&)      = default;
    PerUri(const PerUri&) = default;

    PerUri& operator=(PerUri&&)      = default;
    PerUri& operator=(const PerUri&) = default;

    ~PerUri() = default;

    bool valid() const noexcept { return pop<bool>(); }

    fun::string line() const noexcept { return pop<fun::string>(); };

    const fun::string& key() const noexcept
    {
        return pop<const fun::string&>();
    };

    const fun::string& uri() const noexcept
    {
        return pop<const fun::string&>();
    };
};

inline std::ostream& operator<<(std::ostream& os, const PerUri&)
{
    return os;
}

inline bool operator==(const PerUri&, const PerUri&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_SWC__PERURI_H_
