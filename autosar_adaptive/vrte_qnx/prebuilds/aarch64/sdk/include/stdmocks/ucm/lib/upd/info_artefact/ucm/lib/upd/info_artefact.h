//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/upd/info_artefact.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__INFO_ARTEFACT_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__INFO_ARTEFACT_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/err/error.h"
#include "ucm/lib/fsm/types.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/swc/fs/types.h"
#include "ucm/lib/utl/posix_fio.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class InfoArtefact : virtual protected ucm::mock::Sequence
{
public:
    struct Line
    {
        off_t s_offset_{off_t(-1)};
        off_t e_offset_{off_t(-1)};
        bool hash_valid_{false};
        fun::string hash_type_{""};
        fun::string filename_{""};
        fun::string hash_value_{""};
    };

    using callback_type = std::function<ucm::lib::err::Error(const Line&)>;

    explicit InfoArtefact(fun::string) noexcept {}

    InfoArtefact(InfoArtefact&&)      = default;
    InfoArtefact(const InfoArtefact&) = delete;

    InfoArtefact& operator=(InfoArtefact&&)      = delete;
    InfoArtefact& operator=(const InfoArtefact&) = delete;

    ~InfoArtefact() = default;

    inline const fun::string& file() noexcept
    {
        return pop<const fun::string&>();
    }

    bool verify() noexcept { return pop<bool>(); }

    ucm::lib::err::Error iterate(callback_type& cb) noexcept
    {
        return cb(pop<const InfoArtefact::Line&>());
    }

    static InfoArtefact::Line
    find_infoline(const swc::fs::PathList&, const swc::fs::Path&) noexcept
    {
        return pop<InfoArtefact::Line>();
    }

    std::size_t count() noexcept { return pop<std::size_t>(); }
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__INFO_ARTEFACT_H_
