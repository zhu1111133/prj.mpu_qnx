//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/transaction_factory/ucm/lib/upd/transaction_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_FACTORY_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_FACTORY_H_

#include <memory>

#include "ucm/mock/sequence.h"

#include "ucm/lib/types.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fsm/types.h"
#include "ucm/lib/upd/transaction.h"
#include "ucm/lib/app/core_context.h"
#include "ucm/lib/fun/result.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class TransactionFactory final : virtual protected ucm::mock::Sequence
{
public:
    using Error = lib::err::Error;
    template <typename T>
    using UCMSResult   = lib::fun::Result<T, Error>;
    using objpool_type = lib::mem::ObjectPool<false, Transaction>;
    using pointer_type = objpool_type::pointer_type;
    using unique_ptr_t = typename objpool_type::unique_ptr;

    explicit TransactionFactory(app::CoreContext&, const fun::string&) noexcept
    {}

    TransactionFactory(TransactionFactory&&)      = delete;
    TransactionFactory(const TransactionFactory&) = delete;

    TransactionFactory& operator=(TransactionFactory&&)      = delete;
    TransactionFactory& operator=(const TransactionFactory&) = delete;

    ~TransactionFactory() = default;


    unique_ptr_t
    create(Transaction::Specs&&, bool recover = false) noexcept
    {
        (void)recover;
        return pop<unique_ptr_t>();
    }

    class MemFactory : public objpool_type::Factory
    {
        using Base         = objpool_type::Factory;
        using pointer_type = objpool_type::pointer_type;

        template <class... Rest>
        void operator()(pointer_type pobj, Rest&&... args) noexcept
        {
            pobj->ctor(std::forward<Rest>(args)...);
        }
    };
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_FACTORY_H_
