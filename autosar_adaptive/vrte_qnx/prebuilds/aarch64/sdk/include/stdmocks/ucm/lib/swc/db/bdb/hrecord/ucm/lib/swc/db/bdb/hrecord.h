//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/bdb/hrecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__HRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__HRECORD_H_

#include <cstdint>
#include <type_traits>

#include "ucm/mock/sequence.h"
#include "ucm/lib/swc/hrecord.h"
#include "ucm/lib/swc/db/bdb/header.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/utl/fio_cache.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

class HRecord final : virtual protected ucm::mock::Sequence
{
public:
    explicit HRecord(Header&) noexcept {}
    explicit HRecord(Header&, swc::HRecord&&) noexcept(
        std::is_nothrow_move_constructible<swc::HRecord>::value)
    {}

    HRecord(HRecord&&)      = default;
    HRecord(HRecord const&) = default;

    HRecord& operator=(HRecord&&)      = default;
    HRecord& operator=(HRecord const&) = default;

    ~HRecord() = default;

    lib::err::Error load(lib::utl::FIO_Cache&) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error save(lib::utl::PosixFIO&) noexcept
    {
        return pop<lib::err::Error>();
    }

    swc::HRecord& record() & noexcept;
    swc::HRecord record() && noexcept;
    const swc::HRecord& record() const& noexcept;
};

inline swc::HRecord& HRecord::record() & noexcept
{
    return pop<swc::HRecord&>();
}

inline swc::HRecord HRecord::record() && noexcept
{
    return pop<swc::HRecord>();
}

inline const swc::HRecord& HRecord::record() const& noexcept
{
    return pop<swc::HRecord const&>();
}

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__HRECORD_H_
