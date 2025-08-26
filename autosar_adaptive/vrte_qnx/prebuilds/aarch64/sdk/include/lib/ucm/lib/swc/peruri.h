//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/peruri.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_swc

#ifndef UCMS_PLATFORM__UCM_LIB_SWC__PERURI_H_
#define UCMS_PLATFORM__UCM_LIB_SWC__PERURI_H_

#include <iostream>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/span.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/string_view.h"

/// @addtogroup bosch_vrte_ucm_lib_swc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

/// @class PerUri file_pair.h ucm/lib/swc/peruri.h
/// @ingroup bosch_vrte_ucm_lib_swc
/// @brief
///
class PerUri
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_swc__PerUri, ctor1);
    FRIEND_TEST(Test__ucm_lib_swc__PerUri, ctor2);
    FRIEND_TEST(Test__ucm_lib_swc__PerUri, ctor3);
    FRIEND_TEST(Test__ucm_lib_swc__PerUri, valid);
    FRIEND_TEST(Test__ucm_lib_swc__PerUri, logger);
    FRIEND_TEST(Test_ucm_lib_swc_peruri, operator_eq);
#endif

public:
    explicit PerUri() = default;

    explicit PerUri(const fun::string& line) noexcept;

    explicit PerUri(fun::string&& key, fun::string&& uri) noexcept;

    PerUri(PerUri&&)      = default;
    PerUri(const PerUri&) = default;

    PerUri& operator=(PerUri&&)      = default;
    PerUri& operator=(const PerUri&) = default;

    ~PerUri() = default;

    bool valid() const noexcept;

    fun::string line() const noexcept;

    const fun::string& key() const noexcept;

    const fun::string& uri() const noexcept;

private:
    fun::string key_{};
    fun::string uri_{};
};

std::ostream& operator<<(std::ostream& os, const PerUri& u);
bool operator==(const PerUri& lhs, const PerUri& rhs) noexcept;

inline bool PerUri::valid() const noexcept
{
    return not key_.empty() and not uri_.empty();
}

inline const fun::string& PerUri::key() const noexcept
{
    return key_;
}

inline const fun::string& PerUri::uri() const noexcept
{
    return uri_;
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_SWC__PERURI_H_
