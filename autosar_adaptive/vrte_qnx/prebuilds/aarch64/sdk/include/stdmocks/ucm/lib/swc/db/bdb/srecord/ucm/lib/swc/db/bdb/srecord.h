//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/mocks/ucm/lib/swc/db/bdb/srecord/ucm/lib/swc/db/bdb/srecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       dsh8cob
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__SRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__SRECORD_H_

#include "ucm/lib/swc/srecord.h"
#include "ucm/lib/swc/db/bdb/header.h"

#include "ucm/mock/sequence.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/utl/fio_cache.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

struct SRecord : virtual protected ucm::mock::Sequence

{
    explicit SRecord(Header&) noexcept {}

    explicit SRecord(Header&, swc::SRecord&&) noexcept(
        std::is_nothrow_move_constructible<swc::SRecord>::value)
    {}

    SRecord(SRecord&&)      = default;
    SRecord(SRecord const&) = default;

    SRecord& operator=(SRecord&&)      = default;
    SRecord& operator=(SRecord const&) = default;

    ~SRecord() = default;

    lib::err::Error load(lib::utl::FIO_Cache&) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error save(lib::utl::PosixFIO&) noexcept
    {
        return pop<lib::err::Error>();
    }

    swc::SRecord& record() & noexcept;
    swc::SRecord record() && noexcept;
    const swc::SRecord& record() const& noexcept;
};

inline swc::SRecord& SRecord::record() & noexcept
{
    return pop<swc::SRecord&>();
}

inline swc::SRecord SRecord::record() && noexcept
{
    return pop<swc::SRecord>();
}

inline const swc::SRecord& SRecord::record() const& noexcept
{
    return pop<const swc::SRecord&>();
}

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__SRECORD_H_
