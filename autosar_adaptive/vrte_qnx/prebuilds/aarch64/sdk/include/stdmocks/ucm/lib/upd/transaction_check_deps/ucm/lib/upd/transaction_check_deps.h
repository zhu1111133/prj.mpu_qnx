//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/transaction_check_deps.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Maurizio Lanza (lma1mi)
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_CHECK_DEPS_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_CHECK_DEPS_H_

#include <mutex>
#include "ucm/lib/fun/string.h"

#include "ucm/lib/types.h"
#include "ucm/lib/app/core_context.h"

#include "ucm/lib/upd/phase.h"
#include "ucm/lib/upd/update_context.h"

#include "ucm/lib/upd/db/status.h"
#include "ucm/lib/swc/fs/file_tree.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class TransactionCheckDeps final : virtual protected ucm::mock::Sequence
{
public:
    explicit TransactionCheckDeps(UpdateContext&) noexcept {};

    TransactionCheckDeps(TransactionCheckDeps&&)      = delete;
    TransactionCheckDeps(const TransactionCheckDeps&) = delete;

    TransactionCheckDeps& operator=(TransactionCheckDeps&&)      = delete;
    TransactionCheckDeps& operator=(const TransactionCheckDeps&) = delete;

    ~TransactionCheckDeps() = default;

    ara_error_type check_deps() { return pop<ara_error_type>(); };
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_CHECK_DEPS_H_
