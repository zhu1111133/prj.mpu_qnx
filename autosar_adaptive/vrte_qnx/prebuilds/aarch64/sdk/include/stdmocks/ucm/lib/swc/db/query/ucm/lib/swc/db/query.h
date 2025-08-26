//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/mocks/ucm/lib/swc/db/query/ucm/lib/swc/db/query.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__QUERY_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__QUERY_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/swc/error.h"
#include "ucm/lib/swc/db/result.h"
#include "ucm/lib/swc/db/predicate.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

class Query final : virtual protected ucm::mock::Sequence
{
public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    enum class Type : unsigned
    {
        kCount,
        kSelect,
        kUpdate,
        kInsert,
        kRemove
    };

    explicit Query(Type type) noexcept(
        std::is_nothrow_copy_assignable<Type>::value &&
        std::is_nothrow_constructible<Result>::value &&
        std::is_nothrow_constructible<
            fun::vector<fun::vector<Predicate>>>::value)
        : type_{type}
    {}

    explicit Query(Type type, Result&& result) noexcept(
        std::is_nothrow_copy_assignable<Type>::value &&
        std::is_nothrow_constructible<Result>::value &&
        std::is_nothrow_constructible<
            fun::vector<fun::vector<Predicate>>>::value)
        : type_{type}, result_(std::move(result))
    {}

    Query(Query&&)      = default;
    Query(Query const&) = delete;

    Query& operator=(Query&&)      = default;
    Query& operator=(Query const&) = delete;

    ~Query() = default;

    template <class R, std::enable_if_t<std::is_same<R, IRecord>::value ||
                                            std::is_same<R, HRecord>::value ||
                                            std::is_same<R, SRecord>::value ||
                                            std::is_same<R, FRecord>::value,
                                        bool> = true>
    UCMSResult<bool> filter(const R&) const
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<bool>::FromValue(pop<bool>());
        }

        return UCMSResult<bool>::FromError(pop<lib::err::Error>());
    }

    template <class R, std::enable_if_t<std::is_same<R, IRecord>::value ||
                                            std::is_same<R, HRecord>::value ||
                                            std::is_same<R, SRecord>::value ||
                                            std::is_same<R, FRecord>::value,
                                        bool> = true>
    UCMSResult<fun::vector<R>> filter(const fun::vector<R>&) const
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<fun::vector<R>>::FromValue(pop<fun::vector<R>>());
        }

        return UCMSResult<fun::vector<R>>::FromError(pop<lib::err::Error>());
    }

    template <class R, std::enable_if_t<std::is_same<R, IRecord>::value ||
                                            std::is_same<R, HRecord>::value ||
                                            std::is_same<R, SRecord>::value ||
                                            std::is_same<R, FRecord>::value,
                                        bool> = true>
    UCMSResult<fun::vector<R>> filter(fun::vector<R>&&) const
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<fun::vector<R>>::FromValue(pop<fun::vector<R>>());
        }

        return UCMSResult<fun::vector<R>>::FromError(pop<lib::err::Error>());
    }

    template <class R, std::enable_if_t<std::is_same<R, IRecord>::value ||
                                            std::is_same<R, HRecord>::value ||
                                            std::is_same<R, SRecord>::value ||
                                            std::is_same<R, FRecord>::value,
                                        bool> = true>
    UCMSResult<unique_type> count(const fun::vector<R>&) const
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<unique_type>::FromValue(pop<unique_type>());
        }

        return UCMSResult<unique_type>::FromError(pop<lib::err::Error>());
    }

    void add_ruleset(fun::vector<Predicate>&&) noexcept {}

    void set_uniques(fun::vector<unique_type>&&) noexcept {}

    void q_irecord(bool) noexcept;
    void q_hrecord(bool) noexcept;
    void q_frecord(bool) noexcept;
    void q_srecord(bool) noexcept;

    bool q_irecord() const noexcept;
    bool q_hrecord() const noexcept;
    bool q_frecord() const noexcept;
    bool q_srecord() const noexcept;

    const auto& rulesets() const noexcept;

    Type& type() & noexcept;
    fun::vector<IRecord>& irecords() & noexcept;
    fun::vector<HRecord>& hrecords() & noexcept;
    fun::vector<FRecord>& frecords() & noexcept;
    fun::vector<SRecord>& srecords() & noexcept;
    fun::vector<unique_type>& uniques() & noexcept;

    Type type() && noexcept;
    fun::vector<IRecord> irecords() && noexcept;
    fun::vector<HRecord> hrecords() && noexcept;
    fun::vector<FRecord> frecords() && noexcept;
    fun::vector<SRecord> srecords() && noexcept;
    fun::vector<unique_type> uniques() && noexcept;

    const Type& type() const& noexcept;
    const fun::vector<IRecord>& irecords() const& noexcept;
    const fun::vector<HRecord>& hrecords() const& noexcept;
    const fun::vector<FRecord>& frecords() const& noexcept;
    const fun::vector<SRecord>& srecords() const& noexcept;
    const fun::vector<unique_type>& uniques() const& noexcept;

private:
    Type type_;
    Result result_{};
    bool q_irecord_{false};
    bool q_hrecord_{false};
    bool q_frecord_{false};
    bool q_srecord_{false};
    fun::vector<fun::vector<Predicate>> rulesets_{};
};

inline void Query::q_irecord(bool flag) noexcept
{
    q_irecord_ = flag;
}

inline void Query::q_hrecord(bool flag) noexcept
{
    q_hrecord_ = flag;
}

inline void Query::q_frecord(bool flag) noexcept
{
    q_frecord_ = flag;
}

inline void Query::q_srecord(bool flag) noexcept
{
    q_srecord_ = flag;
}

inline bool Query::q_irecord() const noexcept
{
    return q_irecord_;
}

inline bool Query::q_hrecord() const noexcept
{
    return q_hrecord_;
}

inline bool Query::q_frecord() const noexcept
{
    return q_frecord_;
}

inline bool Query::q_srecord() const noexcept
{
    return q_srecord_;
}

inline const auto& Query::rulesets() const noexcept
{
    return rulesets_;
}

inline Query::Type& Query::type() & noexcept
{
    return type_;
}

inline fun::vector<IRecord>& Query::irecords() & noexcept
{
    return pop<fun::vector<IRecord>&>();
}

inline fun::vector<HRecord>& Query::hrecords() & noexcept
{
    return pop<fun::vector<HRecord>&>();
}

inline fun::vector<FRecord>& Query::frecords() & noexcept
{
    return pop<fun::vector<FRecord>&>();
}

inline fun::vector<SRecord>& Query::srecords() & noexcept
{
    return pop<fun::vector<SRecord>&>();
}

inline fun::vector<unique_type>& Query::uniques() & noexcept
{
    return pop<fun::vector<unique_type>&>();
}

inline Query::Type Query::type() && noexcept
{
    return std::move(type_);
}

inline fun::vector<IRecord> Query::irecords() && noexcept
{
    return pop<fun::vector<IRecord>&&>();
}

inline fun::vector<HRecord> Query::hrecords() && noexcept
{
    return std::move(std::move(result_).hrecords());
}

inline fun::vector<FRecord> Query::frecords() && noexcept
{
    return std::move(std::move(result_).frecords());
}

inline fun::vector<SRecord> Query::srecords() && noexcept
{
    return std::move(std::move(result_).srecords());
}

inline fun::vector<unique_type> Query::uniques() && noexcept
{
    return std::move(std::move(result_).uniques());
}

inline const Query::Type& Query::type() const& noexcept
{
    return type_;
}

inline const fun::vector<unique_type>& Query::uniques() const& noexcept
{
    return result_.uniques();
}

inline const fun::vector<IRecord>& Query::irecords() const& noexcept
{
    return result_.irecords();
}

inline const fun::vector<HRecord>& Query::hrecords() const& noexcept
{
    return result_.hrecords();
}

inline const fun::vector<FRecord>& Query::frecords() const& noexcept
{
    return result_.frecords();
}

inline const fun::vector<SRecord>& Query::srecords() const& noexcept
{
    return result_.srecords();
}

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__QUERY_H_
