//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/cache.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_CACHE_H_
#define UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_CACHE_H_

#include <mutex>
#include <memory>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/mock/sequence.h"
#include "ucm/lib/types.h"
#include "ucm/lib/fun/unordered_map.h"
#include "ucm/lib/log/ref_logger.h"
#include "ucm/lib/utl/object_locker.h"
#include "ucm/lib/utl/shared_locker.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

template <class _Type, class _Key = id_type>
class Cache final : virtual protected ucm::mock::Sequence
{
public:
    using callback_type  = std::function<bool(std::shared_ptr<_Type>&)>;
    using predicate_type = std::function<bool(_Type&)>;

    explicit Cache() noexcept = default;

    Cache(Cache&&) noexcept   = default;
    Cache& operator=(Cache&&) = default;

    Cache(const Cache&)            = default;
    Cache& operator=(const Cache&) = default;

    ~Cache() = default;

    auto size() const noexcept { return pop<size_t>(); }

    void clear() noexcept { pop<void>(); }

    bool any(callback_type&& cb)
    {
        std::unordered_map<_Key, std::shared_ptr<_Type>> store_{};

        store_ = pop<std::unordered_map<_Key, std::shared_ptr<_Type>>&>();
        for (auto it = store_.begin(); it != store_.end(); ++it) {
            if (cb(it->second)) {
                break;
            }
        }
        return pop<bool>();
    }

    bool all(callback_type&& cb)
    {
        return any([&cb](std::shared_ptr<_Type>& arg) { return not cb(arg); });
    }

    void iterate(callback_type&& cb)
    {
        bool res = cb(pop<std::shared_ptr<_Type>&>());
        static_cast<void>(res);
    }

    void erase_if(predicate_type&& cb)
    {
        bool res = cb(*pop<std::shared_ptr<_Type>&>());
        static_cast<void>(res);
    }

    std::shared_ptr<_Type> remove(const _Key&)
    {
        return pop<std::shared_ptr<_Type>>();
    }

    std::shared_ptr<_Type> lookup(const _Key&)
    {
        return pop<std::shared_ptr<_Type>>();
    }

    std::shared_ptr<_Type> create(std::shared_ptr<_Type>)
    {
        return pop<std::shared_ptr<_Type>>();
    }

    std::shared_ptr<_Type>
    create(std::function<_Key()>&& arg_key,
           std::function<std::shared_ptr<_Type>(const _Key&)>&& arg_item)
    {
        auto f_key  = std::move(arg_key);
        auto f_item = std::move(arg_item);
        auto key    = f_key();
        auto item   = f_item(key);

        static_cast<void>(item);

        return pop<std::shared_ptr<_Type>>();
    }

    std::shared_ptr<_Type>
    try_create(std::function<_Key()>&& arg_key,
               std::function<std::shared_ptr<_Type>(const _Key&)>&& arg_item)
    {
        auto f_key  = std::move(arg_key);
        auto f_item = std::move(arg_item);
        auto key    = f_key();
        auto item   = f_item(key);

        static_cast<void>(item);

        return pop<std::shared_ptr<_Type>>();
    }
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_CACHE_H_
