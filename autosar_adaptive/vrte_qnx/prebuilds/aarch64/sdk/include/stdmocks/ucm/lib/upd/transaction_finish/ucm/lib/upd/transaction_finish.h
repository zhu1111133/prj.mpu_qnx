//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/transaction_finish.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Maurizio Lanza (lma1mi)
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_FINISH_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_FINISH_H_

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

class TransactionFinish final : virtual protected ucm::mock::Sequence
{
public:
    explicit TransactionFinish(UpdateContext&) { pop<void>(); };

    TransactionFinish(TransactionFinish&&)      = delete;
    TransactionFinish(const TransactionFinish&) = delete;

    TransactionFinish& operator=(TransactionFinish&&)      = delete;
    TransactionFinish& operator=(const TransactionFinish&) = delete;

    ~TransactionFinish() = default;

    ara_error_type finish() { return pop<ara_error_type>(); }

    bool file_remove_failed() const noexcept { return pop<bool>(); }
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_FINISH_H_
