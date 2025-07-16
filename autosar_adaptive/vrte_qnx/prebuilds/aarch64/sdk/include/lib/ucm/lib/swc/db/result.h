//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/result.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__RESULT_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__RESULT_H_

#include <bitset>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/error.h"
#include "ucm/lib/swc/irecord.h"
#include "ucm/lib/swc/hrecord.h"
#include "ucm/lib/swc/frecord.h"
#include "ucm/lib/swc/srecord.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

class Result final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db__Result, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_db__Result, SetRecords);
#endif

public:
    explicit Result() = default;

    Result(Result&&)      = default;
    Result(Result const&) = delete;

    Result& operator=(Result&&)      = default;
    Result& operator=(Result const&) = delete;

    ~Result() = default;

    /// @brief Get the IRecords from results.
    /// @return type A reference to the vector of IRecord objects.
    fun::vector<IRecord>& irecords() & noexcept;

    /// @brief Get the HRecords from results.
    /// @return type A reference to the vector of HRecord objects.
    fun::vector<HRecord>& hrecords() & noexcept;

    /// @brief Get the FRecords from results.
    /// @return type A reference to the vector of FRecord objects.
    fun::vector<FRecord>& frecords() & noexcept;

    /// @brief Get the SRecords from results.
    /// @return type A reference to the vector of SRecord objects.
    fun::vector<SRecord>& srecords() & noexcept;

    /// @brief Get the unique_type objects from results.
    /// @return type A reference to the vector of unique_type objects.
    fun::vector<unique_type>& uniques() & noexcept;

    /// @brief Get the IRecords from results.
    /// @return type A vector of IRecord objects.
    fun::vector<IRecord> irecords() && noexcept;

    /// @brief Get the HRecords from results.
    /// @return type A vector of HRecord objects.
    fun::vector<HRecord> hrecords() && noexcept;

    /// @brief Get the FRecords from results.
    /// @return type A vector of FRecord objects.
    fun::vector<FRecord> frecords() && noexcept;

    /// @brief Get the SRecords from results.
    /// @return type A vector of SRecord objects.
    fun::vector<SRecord> srecords() && noexcept;

    /// @brief Get the unique_type objects from results.
    /// @return type A vector of unique_type objects.
    fun::vector<unique_type> uniques() && noexcept;

    /// @brief Get the IRecords from results.
    /// @return type A const reference to the vector of IRecord objects.
    const fun::vector<IRecord>& irecords() const& noexcept;

    /// @brief Get the HRecords from results.
    /// @return type A const reference to the vector of HRecord objects.
    const fun::vector<HRecord>& hrecords() const& noexcept;

    /// @brief Get the FRecords from results.
    /// @return type A const reference to the vector of FRecord objects.
    const fun::vector<FRecord>& frecords() const& noexcept;

    /// @brief Get the SRecords from results.
    /// @return type A const reference to the vector of SRecord objects.
    const fun::vector<SRecord>& srecords() const& noexcept;

    /// @brief Get the unique_type objects from results.
    /// @return type A const reference to the vector of unique_type objects.
    const fun::vector<unique_type>& uniques() const& noexcept;

    /// @brief Add an IRecord to the result.
    /// @param[in] rec IRecord object.
    void add_record(IRecord&& rec) noexcept(
        std::is_nothrow_move_constructible<IRecord>::value);

    /// @brief Add an HRecord to the result.
    /// @param[in] rec HRecord object.
    void add_record(HRecord&& rec) noexcept(
        std::is_nothrow_move_constructible<HRecord>::value);

    /// @brief Add an FRecord to the result.
    /// @param[in] rec FRecord object.
    void add_record(FRecord&& rec) noexcept(
        std::is_nothrow_move_constructible<FRecord>::value);

    /// @brief Add an SRecord to the result.
    /// @param[in] rec SRecord object.
    void add_record(SRecord&& rec) noexcept(
        std::is_nothrow_move_constructible<SRecord>::value);

    /// @brief Add an unique_type object to the result.
    /// @param[in] val unique_type object.
    void add_unique(unique_type&& val) noexcept(
        std::is_nothrow_move_constructible<unique_type>::value);

    /// @brief Set count of the number of records in the result.
    /// @param[in] unique_type.
    void set_count(unique_type) noexcept;

    /// @brief Get count of the number of records in the result.
    /// @param[in] unique_type.
    const unique_type& get_count() const noexcept;

    /// @brief Add a vector of unique_type objects to the result.
    /// @param[in] rec vector of unique_type objects.
    void set_uniques(fun::vector<unique_type>&& vals) noexcept(
        std::is_nothrow_move_assignable<fun::vector<unique_type>>::value);

    /// @brief Add a vector of unique_type objects to the result.
    /// @param[in] rec A reference to the vector of unique_type objects.
    void set_uniques(const fun::vector<unique_type>& vals) noexcept(
        std::is_nothrow_copy_assignable<fun::vector<unique_type>>::value);

    /// @brief Add a vector of IRecord objects to the result.
    /// @param[in] rec vector of IRecord objects.
    void set_records(fun::vector<IRecord>&& recs) noexcept(
        std::is_nothrow_move_assignable<fun::vector<IRecord>>::value);

    /// @brief Add a vector of HRecord objects to the result.
    /// @param[in] rec vector of HRecord objects.
    void set_records(fun::vector<HRecord>&& recs) noexcept(
        std::is_nothrow_move_assignable<fun::vector<HRecord>>::value);

    /// @brief Add a vector of FRecord objects to the result.
    /// @param[in] rec vector of FRecord objects.
    void set_records(fun::vector<FRecord>&& recs) noexcept(
        std::is_nothrow_move_assignable<fun::vector<FRecord>>::value);

    /// @brief Add a vector of SRecord objects to the result.
    /// @param[in] rec vector of SRecord objects.
    void set_records(fun::vector<SRecord>&& recs) noexcept(
        std::is_nothrow_move_assignable<fun::vector<SRecord>>::value);

private:
    unique_type count_{0U};
    fun::vector<IRecord> irecords_{};
    fun::vector<HRecord> hrecords_{};
    fun::vector<FRecord> frecords_{};
    fun::vector<SRecord> srecords_{};
    fun::vector<unique_type> uniques_{};
};

inline void Result::set_count(unique_type value) noexcept
{
    count_ = value;
}

inline const unique_type& Result::get_count() const noexcept
{
    return count_;
}

inline fun::vector<IRecord>& Result::irecords() & noexcept
{
    return irecords_;
}

inline fun::vector<HRecord>& Result::hrecords() & noexcept
{
    return hrecords_;
}

inline fun::vector<FRecord>& Result::frecords() & noexcept
{
    return frecords_;
}

inline fun::vector<SRecord>& Result::srecords() & noexcept
{
    return srecords_;
}

inline fun::vector<unique_type>& Result::uniques() & noexcept
{
    return uniques_;
}

inline fun::vector<IRecord> Result::irecords() && noexcept
{
    return std::move(irecords_);
}

inline fun::vector<HRecord> Result::hrecords() && noexcept
{
    return std::move(hrecords_);
}

inline fun::vector<FRecord> Result::frecords() && noexcept
{
    return std::move(frecords_);
}

inline fun::vector<SRecord> Result::srecords() && noexcept
{
    return std::move(srecords_);
}

inline fun::vector<unique_type> Result::uniques() && noexcept
{
    return std::move(uniques_);
}

inline const fun::vector<unique_type>& Result::uniques() const& noexcept
{
    return uniques_;
}

inline const fun::vector<IRecord>& Result::irecords() const& noexcept
{
    return irecords_;
}

inline const fun::vector<HRecord>& Result::hrecords() const& noexcept
{
    return hrecords_;
}

inline const fun::vector<FRecord>& Result::frecords() const& noexcept
{
    return frecords_;
}

inline const fun::vector<SRecord>& Result::srecords() const& noexcept
{
    return srecords_;
}

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__RESULT_H_
