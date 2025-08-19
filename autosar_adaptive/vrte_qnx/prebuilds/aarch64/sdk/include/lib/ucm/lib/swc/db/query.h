// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lib/swc/db/query.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__QUERY_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__QUERY_H_

#include <bitset>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/result.h"

#include "ucm/lib/swc/error.h"
#include "ucm/lib/swc/db/result.h"
#include "ucm/lib/swc/db/predicate.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

/// @brief Can do queries on database records like select and count.
class Query final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db__Query, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db__Query, SetRecord);
    FRIEND_TEST(Test_ucm_lib_swc_db__Query, AddRuleset);
    FRIEND_TEST(Test_ucm_lib_swc_db__Query, Accsessors);
    FRIEND_TEST(Test_ucm_lib_swc_db__Query, CountVector);
    FRIEND_TEST(Test_ucm_lib_swc_db__Query, FilterObject);
    FRIEND_TEST(Test_ucm_lib_swc_db__Query, FilterVector1);
    FRIEND_TEST(Test_ucm_lib_swc_db__Query, FilterVector2);
#endif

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

    explicit Query(Type type) noexcept;

    explicit Query(Type type, Result&& result) noexcept;

    Query(Query&&)      = default;
    Query(Query const&) = delete;

    Query& operator=(Query&&)      = default;
    Query& operator=(Query const&) = delete;

    ~Query() = default;

    /// @brief Filters a record against the rulesets.
    /// To be true, one of the rulesets must be fullfilled.
    /// A ruleset is fullfilled, if all rules are fullfilled.
    /// @tparam R Type of record
    /// @param rec Record that should be filtered
    /// @return If at least one ruleset is fullfilled
    template <class R, std::enable_if_t<std::is_same<R, IRecord>::value ||
                                            std::is_same<R, HRecord>::value ||
                                            std::is_same<R, SRecord>::value ||
                                            std::is_same<R, FRecord>::value,
                                        bool> = true>
    UCMSResult<bool> filter(const R& rec) const noexcept
    {
        bool retval{rulesets_.size() > 0U ? false : true};
        bool failed_filter{false};

        for (auto&& rset : rulesets()) {
            for (auto&& rule : rset) {
                // retval = rule.compare(rec);
                UCMSResult<bool> comp_result{rule.compare(rec)};
                if (not comp_result) {
                    failed_filter = true;
                    break;
                }
                retval = std::move(comp_result).Value();
                if (not retval) {
                    break;
                }
            }
            if (failed_filter) {
                break;
            }
            if (retval) {
                break;
            }
        }

        if (failed_filter) {
            return UCMSResult<bool>::FromError(
                lib::err::Error(lib::err::UCMCode::kFailure));
        }

        return UCMSResult<bool>::FromValue(std::move(retval));
    }

    /// @brief Filters a vector of records
    /// @tparam R Type of record
    /// @param db Vector of records that should be filtered
    /// @return Vector of records for which the rules are fullfilled
    template <class R, std::enable_if_t<std::is_same<R, IRecord>::value ||
                                            std::is_same<R, HRecord>::value ||
                                            std::is_same<R, SRecord>::value ||
                                            std::is_same<R, FRecord>::value,
                                        bool> = true>
    UCMSResult<fun::vector<R>> filter(const fun::vector<R>& db) const noexcept
    {
        fun::vector<R> retval{};

        for (auto&& rec : db) {
            UCMSResult<bool> f_res{filter(rec)};
            if (not f_res) {
                return UCMSResult<fun::vector<R>>::FromError(
                    std::move(f_res).Error());
            }
            if (f_res and f_res.Value()) {
                // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
                retval.push_back(rec);
            }
        }

        return UCMSResult<fun::vector<R>>::FromValue(std::move(retval));
    }

    /// @brief Filters a vector of records
    /// @tparam R Type of record
    /// @param db Vector of records that should be filtered
    /// @return Vector of records for which the rules are fullfilled
    template <class R, std::enable_if_t<std::is_same<R, IRecord>::value ||
                                            std::is_same<R, HRecord>::value ||
                                            std::is_same<R, SRecord>::value ||
                                            std::is_same<R, FRecord>::value,
                                        bool> = true>
    UCMSResult<fun::vector<R>> filter(fun::vector<R>&& db) const noexcept
    {
        fun::vector<R> retval{};

        for (auto&& rec : db) {
            UCMSResult<bool> f_res{filter(rec)};
            if (not f_res) {
                return UCMSResult<fun::vector<R>>::FromError(
                    std::move(f_res).Error());
            }
            if (f_res.Value()) {
                // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
                retval.push_back(std::move(rec));
            }
        }

        return UCMSResult<fun::vector<R>>::FromValue(std::move(retval));
    }

    /// @brief Counts for how many records the rules are fullfilled
    /// @tparam R Type of record
    /// @param db Vector of records
    /// @return For how many records the rules are fullfilled
    template <class R, std::enable_if_t<std::is_same<R, IRecord>::value ||
                                            std::is_same<R, HRecord>::value ||
                                            std::is_same<R, SRecord>::value ||
                                            std::is_same<R, FRecord>::value,
                                        bool> = true>
    UCMSResult<unique_type> count(const fun::vector<R>& db) const noexcept
    {
        unique_type counter{0U};

        for (auto&& rec : db) {
            UCMSResult<bool> f_res{filter(rec)};
            if (not f_res) {
                return UCMSResult<unique_type>::FromError(
                    std::move(f_res).Error());
            }
            if (f_res.Value()) {
                // coverity[autosar_cpp14_a4_7_1_violation:FALSE]#68644: Because the implementation is designed not to overflow
                counter++;
            }
        }

        return UCMSResult<unique_type>::FromValue(std::move(counter));
    }

    /// @brief Add a set of rules to query records.
    /// @param[in] rset Vector of Predicate objects.
    void add_ruleset(fun::vector<Predicate>&& rset) noexcept;

    /// @brief Set unique_types of records.
    /// @param[in] value Vector of unique_type objects.
    void set_uniques(fun::vector<unique_type>&& value) noexcept;

    /// @brief Set flag to query IRecords using this query object.
    /// @param[in] bool A boolean flag, true if the query should search for IRecord objects.
    void q_irecord(bool) noexcept;

    /// @brief Set flag to query HRecords using this query object.
    /// @param[in] bool A boolean flag, true if the query should search for HRecord objects.
    void q_hrecord(bool) noexcept;

    /// @brief Set flag to query FRecords using this query object.
    /// @param[in] bool A boolean flag, true if the query should search for FRecord objects.
    void q_frecord(bool) noexcept;

    /// @brief Set flag to query SRecords using this query object.
    /// @param[in] bool A boolean flag, true if the query should search for SRecord objects.
    void q_srecord(bool) noexcept;

    /// @brief Get flag to query IRecords using this query object.
    /// @return bool A boolean flag, true if the query will search for IRecord objects.
    bool q_irecord() const noexcept;

    /// @brief Get flag to query HRecords using this query object.
    /// @return bool A boolean flag, true if the query will search for HRecord objects.
    bool q_hrecord() const noexcept;

    /// @brief Get flag to query FRecords using this query object.
    /// @return bool A boolean flag, true if the query will search for FRecord objects.
    bool q_frecord() const noexcept;

    /// @brief Get flag to query SRecords using this query object.
    /// @return bool A boolean flag, true if the query will search for SRecord objects.
    bool q_srecord() const noexcept;

    /// @brief Get Rulesets object.
    /// @return bool A vector of ruleset objects.
    const fun::vector<fun::vector<Predicate>>& rulesets() const noexcept;

    /// @brief Get the type of query to be executed using this query object.
    /// @return type The reference to type object of query.
    Type& type() & noexcept;

    /// @brief Get the IRecords from results after executing this query.
    /// @return type A reference to the vector of IRecord objects.
    fun::vector<IRecord>& irecords() & noexcept;

    /// @brief Get the HRecords from results after executing this query.
    /// @return type A reference to the vector of HRecord objects.
    fun::vector<HRecord>& hrecords() & noexcept;

    /// @brief Get the FRecords from results after executing this query.
    /// @return type A reference to the vector of FRecord objects.
    fun::vector<FRecord>& frecords() & noexcept;

    /// @brief Get the SRecords from results after executing this query.
    /// @return type A reference to the vector of SRecord objects.
    fun::vector<SRecord>& srecords() & noexcept;

    /// @brief Get the unique_type objects from results after executing this query.
    /// @return type A reference to the vector of unique_type objects.
    fun::vector<unique_type>& uniques() & noexcept;

    /// @brief Get the type of query to be executed using this query object.
    /// @return type The type object of query.
    Type type() && noexcept;

    /// @brief Get the IRecords from results after executing this query.
    /// @return type A vector of IRecord objects.
    fun::vector<IRecord> irecords() && noexcept;

    /// @brief Get the HRecords from results after executing this query.
    /// @return type A vector of HRecord objects.
    fun::vector<HRecord> hrecords() && noexcept;

    /// @brief Get the FRecords from results after executing this query.
    /// @return type A vector of FRecord objects.
    fun::vector<FRecord> frecords() && noexcept;

    /// @brief Get the SRecords from results after executing this query.
    /// @return type A vector of SRecord objects.
    fun::vector<SRecord> srecords() && noexcept;

    /// @brief Get the unique_types from results after executing this query.
    /// @return type A vector of unique_types objects.
    fun::vector<unique_type> uniques() && noexcept;

    /// @brief Get the type of query to be executed using this query object.
    /// @return type The const reference to type object of query.
    const Type& type() const& noexcept;

    /// @brief Get the IRecords from results after executing this query.
    /// @return type A const reference to the vector of IRecord objects.
    const fun::vector<IRecord>& irecords() const& noexcept;

    /// @brief Get the IRecords from results after executing this query.
    /// @return type A const reference to the vector of IRecord objects.
    const fun::vector<HRecord>& hrecords() const& noexcept;

    /// @brief Get the IRecords from results after executing this query.
    /// @return type A const reference to the vector of IRecord objects.
    const fun::vector<FRecord>& frecords() const& noexcept;

    /// @brief Get the IRecords from results after executing this query.
    /// @return type A const reference to the vector of IRecord objects.
    const fun::vector<SRecord>& srecords() const& noexcept;

    /// @brief Get the IRecords from results after executing this query.
    /// @return type A const reference to the vector of IRecord objects.
    const fun::vector<unique_type>& uniques() const& noexcept;

private:
    Type type_{};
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

inline const fun::vector<fun::vector<Predicate>>&
Query::rulesets() const noexcept
{
    return rulesets_;
}

inline Query::Type& Query::type() & noexcept
{
    return type_;
}

inline fun::vector<IRecord>& Query::irecords() & noexcept
{
    return result_.irecords();
}

inline fun::vector<HRecord>& Query::hrecords() & noexcept
{
    return result_.hrecords();
}

inline fun::vector<FRecord>& Query::frecords() & noexcept
{
    return result_.frecords();
}

inline fun::vector<SRecord>& Query::srecords() & noexcept
{
    return result_.srecords();
}

inline fun::vector<unique_type>& Query::uniques() & noexcept
{
    return result_.uniques();
}

inline Query::Type Query::type() && noexcept
{
    return std::move(type_);
}

inline fun::vector<IRecord> Query::irecords() && noexcept
{
    return std::move(result_).irecords();
}

inline fun::vector<HRecord> Query::hrecords() && noexcept
{
    return std::move(result_).hrecords();
}

inline fun::vector<FRecord> Query::frecords() && noexcept
{
    return std::move(result_).frecords();
}

inline fun::vector<SRecord> Query::srecords() && noexcept
{
    return std::move(result_).srecords();
}

inline fun::vector<unique_type> Query::uniques() && noexcept
{
    return std::move(result_).uniques();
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
