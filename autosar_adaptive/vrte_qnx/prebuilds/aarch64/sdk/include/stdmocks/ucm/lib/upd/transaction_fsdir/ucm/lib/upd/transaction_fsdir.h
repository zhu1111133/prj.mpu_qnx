//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/transaction_fsdir/ucm/lib/upd/transaction_fsdir.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_FSDIR_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_FSDIR_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/utl/posix_fd.h"
#include "ucm/lib/utl/posix_dir.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class TransactionFsdir final : virtual protected ucm::mock::Sequence
{
public:
    explicit TransactionFsdir(fun::string&&) noexcept {}

    TransactionFsdir(TransactionFsdir&&)      = default;
    TransactionFsdir(const TransactionFsdir&) = delete;

    TransactionFsdir& operator=(TransactionFsdir&&)      = delete;
    TransactionFsdir& operator=(const TransactionFsdir&) = delete;

    ~TransactionFsdir() = default;

    const fun::string& root() const noexcept
    { return pop<const fun::string&>(); }

    const fun::string& pkgdir() const noexcept
    { return pop<const fun::string&>(); }

    lib::err::Error reset() noexcept
    { return pop<lib::err::Error>(); }

    lib::err::Error create() noexcept
    { return pop<lib::err::Error>(); }

    lib::err::Error reset_pkgdir() noexcept
    { return pop<lib::err::Error>(); }

    bool verify_paths() noexcept
    { return pop<bool>(); }
};


}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_FSDIR_H_
