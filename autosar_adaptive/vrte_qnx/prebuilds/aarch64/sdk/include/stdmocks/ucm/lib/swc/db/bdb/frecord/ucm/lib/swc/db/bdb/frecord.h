//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/bdb/frecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FRECORD_H_

#include <cstdint>
#include <type_traits>

#include "ucm/mock/sequence.h"
#include "ucm/lib/swc/frecord.h"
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

class FRecord final : virtual protected ucm::mock::Sequence
{
public:
    explicit FRecord(Header&) noexcept {}
    explicit FRecord(Header&, swc::FRecord&&) noexcept {}

    FRecord(FRecord&&)      = default;
    FRecord(FRecord const&) = default;

    FRecord& operator=(FRecord&&)      = default;
    FRecord& operator=(FRecord const&) = default;

    ~FRecord() = default;

    lib::err::Error load(lib::utl::FIO_Cache&)
    { return pop<lib::err::Error>(); }

    lib::err::Error save(lib::utl::PosixFIO&) { return pop<lib::err::Error>(); }

    swc::FRecord& record() & noexcept;
    swc::FRecord record() && noexcept;
    const swc::FRecord& record() const& noexcept;
};

inline swc::FRecord& FRecord::record() & noexcept
{
    return pop<swc::FRecord&>();
}

inline swc::FRecord FRecord::record() && noexcept
{
    return pop<swc::FRecord>();
}

inline const swc::FRecord& FRecord::record() const& noexcept
{
    return pop<swc::FRecord const&>();
}

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FRECORD_H_
