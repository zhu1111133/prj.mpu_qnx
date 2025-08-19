//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/model/autosar_settings/ucm/lib/cfg/model/autosar_settings.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__CRYPTOPROVIDERFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__CRYPTOPROVIDERFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string_view.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

class CryptoProvider final : protected virtual mock::Sequence
{
public:
    explicit CryptoProvider(const UCMSFlatBuffer::CryptoProvider&) noexcept
    {}
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    CryptoProvider(CryptoProvider&&)      = default;
    CryptoProvider(const CryptoProvider&) = delete;

    CryptoProvider& operator=(CryptoProvider&&)      = delete;
    CryptoProvider& operator=(const CryptoProvider&) = delete;

    ~CryptoProvider() = default;

    lib::err::Error parse() const noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::fun::string_view name() const noexcept
    {
        return pop<lib::fun::string_view>();
    }

    lib::fun::string_view instance_specifier() const noexcept
    {
        return pop<lib::fun::string_view>();
    }
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__AUTOSARSETFBS_H_
