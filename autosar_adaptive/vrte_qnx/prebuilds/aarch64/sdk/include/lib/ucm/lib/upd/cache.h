//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by  Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/cache.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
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
class Cache final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__Cache, Any);
    FRIEND_TEST(Test__ucm_lib_upd__Cache, All);
    FRIEND_TEST(Test__ucm_lib_upd__Cache, CTor);
    FRIEND_TEST(Test__ucm_lib_upd__Cache, Create);
    FRIEND_TEST(Test__ucm_lib_upd__Cache, Lookup);
    FRIEND_TEST(Test__ucm_lib_upd__Cache, Remove);
    FRIEND_TEST(Test__ucm_lib_upd__Cache, EraseIf);
    FRIEND_TEST(Test__ucm_lib_upd__Cache, TryCreate);
#endif

    using store_t = typename fun::unordered_map<_Key, std::shared_ptr<_Type>>;
    using store_size_t = typename store_t::size_type;

public:
    using callback_type  = std::function<bool(std::shared_ptr<_Type>&)>;
    using predicate_type = std::function<bool(_Type&)>;

    explicit Cache() {}

    Cache(Cache&&)      = default;
    Cache(const Cache&) = default;

    Cache& operator=(Cache&&)      = default;
    Cache& operator=(const Cache&) = default;

    ~Cache() = default;

    store_size_t size() const noexcept
    {
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #61941: The unique_lock locks the mutex
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<std::mutex> lock{mutex_};
        return store_.size();
    }

    void clear() noexcept
    {
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #61941: The unique_lock locks the mutex
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<std::mutex> lock{mutex_};
        cache_reset();
        store_.clear();
    }

    bool any(callback_type&& cb)
    {
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #61941: The unique_lock locks the mutex
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<std::mutex> lock{mutex_};
        for (auto it{store_.begin()}; it != store_.end(); ++it) {
            if (cb(it->second)) {
                return true;
            }
        }
        return false;
    }

    bool all(callback_type&& cb)
    {
        return not any(
            [&cb](std::shared_ptr<_Type>& arg) -> bool { return not cb(arg); });
    }

    void iterate(callback_type&& cb) { all(std::move(cb)); }

    void erase_if(predicate_type&& pred)
    {
        auto predicate{std::move(pred)};

        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #61941: The unique_lock locks the mutex
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<std::mutex> lock{mutex_};

        for (auto it{store_.begin()}; it != store_.end();) {
            try {
                //auto item = lockit(it->second);
                //if (predicate(item)) {
                if (predicate(*(it->second))) {
                    it = store_.erase(it);
                }
                else {
                    ++it;
                }
            } catch (...) {
                ++it;
            }
        }

        cache_reset();
    }

    std::shared_ptr<_Type> remove(const _Key& key) noexcept
    {
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #61941: The unique_lock locks the mutex
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<std::mutex> lock{mutex_};

        cache_reset(key);

        auto lk{store_.find(key)};
        if (lk != store_.end()) {
            //auto element = lockit(lk->second);
            auto element{lk->second};
            static_cast<void>(store_.erase(lk));
            return element;
        }

        log_error() << "'" << key << "' not found in cache";
        return nullptr;
    }

    std::shared_ptr<_Type> lookup(const _Key& key) noexcept
    {
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #61941: The unique_lock locks the mutex
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<std::mutex> lock{mutex_};

        if (cached_) {
            if (key == cached_->key()) {
                //return lockit(cached_);
                return cached_;
            }
        }

        auto lk{store_.find(key)};
        if (lk != store_.end()) {
            //return lockit(cache_update(lk->second));
            return cache_update(lk->second);
        }

        log_error() << "Cache element '" << key << "' not found";
        return nullptr;
    }

    std::shared_ptr<_Type> create(std::shared_ptr<_Type> item)
    {
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #61941: The unique_lock locks the mutex
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<std::mutex> lock{mutex_};
        return create_nolock(item);
    }

    std::shared_ptr<_Type>
    create(std::function<_Key()>&& arg_key,
           std::function<std::shared_ptr<_Type>(const _Key&)>&& arg_item)
    {
        auto f_key{std::move(arg_key)};
        auto f_item{std::move(arg_item)};

        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #61941: The unique_lock locks the mutex
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<std::mutex> lock{mutex_};

        auto key{f_key()};
        auto val{store_.find(key)};
        while (val != store_.end()) {
            key = f_key();
            val = store_.find(key);
        }

        auto item{f_item(key)};
        return create_nolock(item);
    }

    std::shared_ptr<_Type>
    try_create(std::function<_Key()>&& arg_key,
               std::function<std::shared_ptr<_Type>(const _Key&)>&& arg_item)
    {
        auto f_key{std::move(arg_key)};
        auto f_item{std::move(arg_item)};

        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #61941: The unique_lock locks the mutex
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex
        std::unique_lock<std::mutex> lock{mutex_};

        auto key{f_key()};
        auto val{store_.find(key)};
        if (val != store_.end()) {
            return cache_update(val->second);
        }
        else {
            auto item{f_item(key)};
            return create_nolock(item);
        }
    }

private:
    mutable std::mutex mutex_{};

    std::shared_ptr<_Type> cached_{};
    store_t store_{};

    std::shared_ptr<_Type>&
    cache_update(std::shared_ptr<_Type>& element) noexcept
    {
        cached_ = element;
        return cached_;
    }

    void cache_reset() noexcept { cached_.reset(); }

    void cache_reset(const _Key& key) noexcept
    {
        if (cached_) {
            if (key == cached_->key()) {
                cached_.reset();
            }
        }
    }


    void cache_reset(std::shared_ptr<_Type>& element) noexcept
    {
        if (cached_) {
            if (element->key() == cached_->key()) {
                cached_.reset();
            }
        }
    }

    std::shared_ptr<_Type> create_nolock(std::shared_ptr<_Type>& element)
    {
        auto lk{store_.find(element->key())};
        if (lk != store_.end()) {
            //return lockit(cache_update(lk->second));
            return cache_update(lk->second);
        }
        else {
            auto kvpair{store_.emplace(element->key(), element)};
            //return lockit(cache_update(kvpair.first->second));
            return cache_update(kvpair.first->second);
        }
    }

    //    std::shared_ptr<_Type> lockit(std::shared_ptr<_Type>& element)
    //    {
    //        auto locked_element =
    //                lib::utl::SharedLocker<_Type>::lockit(element);
    //        locked_element->touch();
    //        return std::move(locked_element);
    //    }
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_TRANSACTION_CACHE_H_
