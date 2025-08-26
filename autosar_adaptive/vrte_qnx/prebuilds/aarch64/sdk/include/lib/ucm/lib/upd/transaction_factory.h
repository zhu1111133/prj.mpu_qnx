//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/transaction_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_FACTORY_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_FACTORY_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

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

/// @class TransactionFactory transaction_factory.h ucm/lib/dbs/transaction_factory.h
/// @ingroup bosch_vrte_ucm_lib_upd
/// @brief A class to handle creations os Transaction objects.
/// The class handles creation of Transaction objects. There are two modes of
/// creation supported by it - create and restore.
///
class TransactionFactory final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__TransactionFactory, ctor);
    FRIEND_TEST(Test__ucm_lib_upd__TransactionFactory, ctor1);
#endif

    static fun::string
    pathname(const id_type id, const fun::string& grootfs) noexcept;

public:
    using Error = lib::err::Error;
    template <typename T>
    using UCMSResult   = lib::fun::Result<T, Error>;
    using objpool_type = lib::mem::ObjectPool<false, Transaction>;
    using pointer_type = objpool_type::pointer_type;
    using unique_ptr_t = typename objpool_type::unique_ptr;

private:
    static std::uint32_t get_objpool_size(app::CoreContext& context) noexcept;

    static std::uint64_t get_per_frequency(app::CoreContext& context) noexcept;

public:
    explicit TransactionFactory(app::CoreContext& context,
                                const fun::string& grootfs) noexcept;

    TransactionFactory(TransactionFactory&&)      = delete;
    TransactionFactory(const TransactionFactory&) = delete;

    TransactionFactory& operator=(TransactionFactory&&)      = delete;
    TransactionFactory& operator=(const TransactionFactory&) = delete;

    ~TransactionFactory() = default;

    unique_ptr_t
    create(Transaction::Specs&& specs, bool recover = false) noexcept;

private:
    UCMSResult<Transaction::Args>
    args_from_specs(Transaction::Specs&& specs) noexcept;

    bool state_from_args(Transaction::Args& args) noexcept;

    app::CoreContext& context_;
    const fun::string& grootfs_;
    objpool_type pool_;
    objpool_type::Factory memfactory_{};
    std::uint64_t per_frequency_;
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_FACTORY_H_
