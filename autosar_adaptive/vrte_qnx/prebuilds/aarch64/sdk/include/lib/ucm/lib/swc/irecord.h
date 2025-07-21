//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/irecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__IRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__IRECORD_H_

#include "ucm/lib/fun/vector.h"
#include <iostream>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/types.h"
#include "ucm/lib/swc/swcdes.h"
#include "ucm/lib/swc/depunit.h"
#include "ucm/lib/swc/deprule.h"
#include "ucm/lib/swc/category.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

class IRecord
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc__IRecord, CTor1);
    FRIEND_TEST(Test_ucm_lib_swc__IRecord, CTor2);
    FRIEND_TEST(Test_ucm_lib_swc__IRecord, CTor3);
    FRIEND_TEST(Test_ucm_lib_swc__IRecord, CTor4);
    FRIEND_TEST(Test_ucm_lib_swc__IRecord, CTor5);
    FRIEND_TEST(Test_ucm_lib_swc__IRecord, CTor6);
    FRIEND_TEST(Test_ucm_lib_swc__IRecord, CTor7);
    FRIEND_TEST(Test_ucm_lib_swc__IRecord, CTor8);
    FRIEND_TEST(Test_ucm_lib_swc__IRecord, CTor9);
    FRIEND_TEST(Test_ucm_lib_swc__IRecord, MoveMembers1);
    FRIEND_TEST(Test_ucm_lib_swc__IRecord, MoveMembers2);
#endif

public:
    explicit IRecord() = default;

    explicit IRecord(unique_type&& unique, DepUnit&& depunit,
                     fun::vector<DepRule>&& deprules, SwcDes&& swcdes,
                     Category&& category) noexcept;

    explicit IRecord(const unique_type& unique, DepUnit&& depunit,
                     fun::vector<DepRule>&& deprules, SwcDes&& swcdes) noexcept;

    explicit IRecord(DepUnit&& depunit, fun::vector<DepRule>&& deprules,
                     SwcDes&& swcdes) noexcept;

    explicit IRecord(DepUnit&& depunit, fun::vector<DepRule>&& deprules,
                     SwcDes&& swcdes, Category&& category) noexcept;

    explicit IRecord(DepUnit&& depunit, SwcDes&& swcdes) noexcept;

    IRecord(IRecord&&)      = default;
    IRecord(IRecord const&) = default;

    IRecord& operator=(IRecord&&)      = default;
    IRecord& operator=(IRecord const&) = default;

    virtual ~IRecord() = default;

    /// @brief Set the unique_type of the IRecord.
    /// @param[in] unique_type of the IRecord.
    void set_unique(unique_type&&) noexcept;

    /// @brief Set the unique_type of the IRecord.
    /// @param[in] unique_type of the IRecord.
    void set_unique(const unique_type&) noexcept;

    /// @brief Get the DepUnit of the IRecord.
    /// @return A DepUnit object of the IRecord.
    DepUnit& swunit() & noexcept;

    /// @brief Get the unique_type of the IRecord.
    /// @return unique_type of the IRecord.
    unique_type& unique() & noexcept;

    /// @brief Get the rules of the IRecord.
    /// @return vector of deprules of the IRecord.
    fun::vector<DepRule>& deprules() & noexcept;

    /// @brief Get the DepUnit of the IRecord.
    /// @return A DepUnit object of the IRecord.
    DepUnit swunit() && noexcept;

    /// @brief Get the unique_type of the IRecord.
    /// @return unique_type of the IRecord.
    unique_type unique() && noexcept;

    /// @brief Get the rules of the IRecord.
    /// @return vector of deprules of the IRecord.
    fun::vector<DepRule> deprules() && noexcept;

    /// @brief Get the DepUnit of the IRecord.
    /// @return A DepUnit object of the IRecord.
    const DepUnit& swunit() const& noexcept;

    /// @brief Get the unique_type of the IRecord.
    /// @return unique_type of the IRecord.
    const unique_type& unique() const& noexcept;

    /// @brief Get the rules of the IRecord.
    /// @return vector of deprules of the IRecord.
    const fun::vector<DepRule>& deprules() const& noexcept;

    /// @brief Function returns SwC general information
    /// @param[out] SwcDes SwC description object
    SwcDes& swcdes() & noexcept;

    /// @brief Get the SwcDes of the IRecord.
    /// @return SwcDes of the IRecord.
    SwcDes swcdes() && noexcept;

    /// @brief Get the SwcDes of the IRecord.
    /// @return SwcDes of the IRecord.
    const SwcDes& swcdes() const& noexcept;

    /// @brief Get the SWName of DepUnit of the IRecord.
    /// @return String containing the SWName.
    const fun::string& swname() const noexcept;

    /// @brief Get the Version of DepUnit of the IRecord.
    /// @return A Version object containing the Version of the DepUnit.
    const Version& version() const noexcept;

    /// @brief Get the category.
    /// @return Constant reference to the Category.
    const Category& category() const noexcept;

    /// @brief Set the category.
    void category(Category&& category) noexcept;

protected:
    unique_type unique_{};
    DepUnit swunit_{};
    fun::vector<DepRule> deprules_{};
    SwcDes swcdes_{};
    Category category_{};
};

std::ostream& operator<<(std::ostream& os, const IRecord& rec);

inline void IRecord::set_unique(unique_type&& unique) noexcept
{
    unique_ = std::move_if_noexcept(unique);
}

inline void IRecord::set_unique(const unique_type& unique) noexcept
{
    unique_ = unique;
}

inline unique_type& IRecord::unique() & noexcept
{
    return unique_;
}

inline DepUnit& IRecord::swunit() & noexcept
{
    return swunit_;
}

inline SwcDes& IRecord::swcdes() & noexcept
{
    return swcdes_;
}

inline fun::vector<DepRule>& IRecord::deprules() & noexcept
{
    return deprules_;
}

inline DepUnit IRecord::swunit() && noexcept
{
    return std::move(swunit_);
}

inline SwcDes IRecord::swcdes() && noexcept
{
    return std::move(swcdes_);
}

inline unique_type IRecord::unique() && noexcept
{
    return std::move(unique_);
}

inline fun::vector<DepRule> IRecord::deprules() && noexcept
{
    return std::move(deprules_);
}

inline const unique_type& IRecord::unique() const& noexcept
{
    return unique_;
}

inline const DepUnit& IRecord::swunit() const& noexcept
{
    return swunit_;
}

inline const SwcDes& IRecord::swcdes() const& noexcept
{
    return swcdes_;
}

inline const fun::vector<DepRule>& IRecord::deprules() const& noexcept
{
    return deprules_;
}

inline const fun::string& IRecord::swname() const noexcept
{
    return swunit_.swname();
}

inline const Version& IRecord::version() const noexcept
{
    return swunit_.version();
}

inline const Category& IRecord::category() const noexcept
{
    return category_;
}

inline void IRecord::category(Category&& category) noexcept
{
    category_ = std::move(category);
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__IRECORD_H_
