//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/frecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__FRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__FRECORD_H_

#include "ucm/lib/fun/vector.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/types.h"
#include "ucm/lib/swc/peruri.h"
#include "ucm/lib/swc/depunit.h"
#include "ucm/lib/pkg/mnf/model/manifest.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

class FRecord
{
#if defined(UCMS_GTEST_SOURCES)
    friend class Test_ucm_lib_swc_Fileops;
    FRIEND_TEST(Test_ucm_lib_swc_frecord, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_frecord, CTor2);
    FRIEND_TEST(Test_ucm_lib_swc_frecord, CTor3);
    FRIEND_TEST(Test_ucm_lib_swc_frecord, CTor4);
    FRIEND_TEST(Test_ucm_lib_swc_frecord, CTor5);
    FRIEND_TEST(Test_ucm_lib_swc_frecord, CTor6);
    FRIEND_TEST(Test_ucm_lib_swc_frecord, CTor7);
    FRIEND_TEST(Test_ucm_lib_swc_frecord, add_pu);
    FRIEND_TEST(Test_ucm_lib_swc_frecord, MoveMembers1);
    FRIEND_TEST(Test_ucm_lib_swc_frecord, MoveMembers2);
#endif

public:
    enum class Type : unsigned
    {
        kCurr,
        kNext,
        kRemove
    };

    explicit FRecord() = default;

    explicit FRecord(unique_type&& unique, unique_type&& cookie, Type&& type,
                     DepUnit&& swunit, fun::string&& fsroot,
                     fun::vector<fun::string>&& fslist,
                     fun::vector<PerUri>&& pulist) noexcept;

    explicit FRecord(unique_type&& unique, unique_type&& cookie, Type&& type,
                     DepUnit&& swunit, fun::string&& fsroot,
                     fun::vector<fun::string>&& fslist) noexcept;

    explicit FRecord(unique_type unique, unique_type cookie, const Type& type,
                     DepUnit&& swunit, const fun::string& fsroot,
                     fun::vector<fun::string>&& fslist,
                     fun::vector<PerUri>&& pulist) noexcept;

    explicit FRecord(unique_type unique, unique_type cookie, const Type& type,
                     DepUnit&& swunit, fun::string&& fsroot,
                     fun::vector<fun::string>&& fslist) noexcept;

    explicit FRecord(Type&& type, DepUnit&& swunit, fun::string&& fsroot,
                     fun::vector<fun::string>&& fslist,
                     fun::vector<PerUri>&& pulist) noexcept;

    explicit FRecord(Type&& type, DepUnit&& swunit, fun::string&& fsroot,
                     fun::vector<fun::string>&& fslist) noexcept;

    FRecord(FRecord&&)      = default;
    FRecord(FRecord const&) = default;

    FRecord& operator=(FRecord&&)      = default;
    FRecord& operator=(FRecord const&) = default;

    virtual ~FRecord() = default;

    static const char* type2str(Type) noexcept;

    /// @brief Set Type of the FRecord.
    /// @param[in] type Type of the FRecord.
    void set_type(Type&&) noexcept;

    /// @brief Set FSRoot of the FRecord.
    /// @return string A root path argument of string type.
    void set_fsroot(fun::string&&) noexcept;

    /// @brief Get the Type of the FRecord.
    /// @return Type of the FRecord.
    Type& type() & noexcept;

    /// @brief Get the DepUnit of the FRecord.
    /// @return A DepUnit object of the FRecord.
    DepUnit& swunit() & noexcept;

    /// @brief Get the Unique_type of the FRecord.
    /// @return unique_type of FRecord.
    unique_type& unique() & noexcept;

    /// @brief Get the Cookie of the FRecord.
    /// @return cookie of unique_type of FRecord.
    unique_type& cookie() & noexcept;

    /// @brief Get the FSRoot of the FRecord.
    /// @return A String containing the FSRoot.
    fun::string& fsroot() & noexcept;

    /// @brief Get the list of files in the FRecord.
    /// @return A Vector of strings of file names in the FRecord.
    fun::vector<fun::string>& fslist() & noexcept;

    /// @brief Get the list of files in the FRecord.
    /// @return A Vector of strings of file names in the FRecord.
    fun::vector<PerUri>& pulist() & noexcept;

    /// @brief Get the Type of the FRecord.
    /// @return Type of the FRecord.
    Type type() && noexcept;

    /// @brief Get the DepUnit of the FRecord.
    /// @return A DepUnit object of the FRecord.
    DepUnit swunit() && noexcept;

    /// @brief Get the Unique_type of the FRecord.
    /// @return unique_type of FRecord.
    unique_type unique() && noexcept;

    /// @brief Get the Cookie of the FRecord.
    /// @return cookie of unique_type of FRecord.
    unique_type cookie() && noexcept;

    /// @brief Get the FSRoot of the FRecord.
    /// @return A String containing the FSRoot.
    fun::string fsroot() && noexcept;

    /// @brief Get the list of files in the FRecord.
    /// @return A Vector of strings of file names in the FRecord.
    fun::vector<fun::string> fslist() && noexcept;

    /// @brief Get the list of uri locations in the FRecord.
    /// @return A Vector of PerUri objects in the FRecord.
    fun::vector<PerUri> pulist() && noexcept;

    /// @brief Get the Type of the FRecord.
    /// @return Type of the FRecord.
    const Type& type() const& noexcept;

    /// @brief Get the DepUnit of the FRecord.
    /// @return A DepUnit object of the FRecord.
    const DepUnit& swunit() const& noexcept;

    /// @brief Get the Unique_type of the FRecord.
    /// @return unique_type of FRecord.
    const unique_type& unique() const& noexcept;

    /// @brief Get the Cookie of the FRecord.
    /// @return cookie of unique_type of FRecord.
    const unique_type& cookie() const& noexcept;

    /// @brief Get the FSRoot of the FRecord.
    /// @return A String containing the FSRoot.
    const fun::string& fsroot() const& noexcept;

    /// @brief Get the list of files in the FRecord.
    /// @return A Vector of strings of file names in the FRecord.
    const fun::vector<fun::string>& fslist() const& noexcept;

    /// @brief Get the list of uri locations in the FRecord.
    /// @return A Vector of PerUri objects in the FRecord.
    const fun::vector<PerUri>& pulist() const& noexcept;

    /// @brief Get the SWName of DepUnit of the FRecord.
    /// @return A String containing the SWName.
    const fun::string& swname() const noexcept;

    /// @brief Get the Version of DepUnit of the FRecord.
    /// @return A Version object containing the Version of the DepUnit.
    const Version& version() const noexcept;

    /// @brief Add the PerUri object to the FRecord.
    /// @param[in] pu PerUri object
    /// @param[in] only_if_proc_exists If this is set to true, pu will be added only if there is already a PerUri in the list for the same process.
    /// @return Returns true if the pu is added false if not.
    bool add_pu(PerUri&& pu, bool only_if_proc_exists = true) noexcept;

protected:
    Type type_{};
    DepUnit swunit_{};
    unique_type unique_{};
    unique_type cookie_{};
    fun::string fsroot_{};
    fun::vector<fun::string> fslist_{};
    fun::vector<PerUri> pulist_{};
};

std::ostream& operator<<(std::ostream& os, const FRecord& rec);

inline void FRecord::set_type(Type&& type) noexcept
{
    type_ = std::move(type);
}

inline void FRecord::set_fsroot(fun::string&& value) noexcept
{
    fsroot_ = std::move_if_noexcept(value);
}

inline FRecord::Type& FRecord::type() & noexcept
{
    return type_;
}

inline DepUnit& FRecord::swunit() & noexcept
{
    return swunit_;
}

inline unique_type& FRecord::unique() & noexcept
{
    return unique_;
}

inline unique_type& FRecord::cookie() & noexcept
{
    return cookie_;
}

inline fun::string& FRecord::fsroot() & noexcept
{
    return fsroot_;
}

inline fun::vector<fun::string>& FRecord::fslist() & noexcept
{
    return fslist_;
}

inline fun::vector<PerUri>& FRecord::pulist() & noexcept
{
    return pulist_;
}

inline FRecord::Type FRecord::type() && noexcept
{
    return type_;
}

inline DepUnit FRecord::swunit() && noexcept
{
    return std::move(swunit_);
}

inline unique_type FRecord::unique() && noexcept
{
    return std::move(unique_);
}

inline unique_type FRecord::cookie() && noexcept
{
    return std::move(cookie_);
}

inline fun::string FRecord::fsroot() && noexcept
{
    return std::move(fsroot_);
}

inline fun::vector<fun::string> FRecord::fslist() && noexcept
{
    return std::move(fslist_);
}

inline fun::vector<PerUri> FRecord::pulist() && noexcept
{
    return std::move(pulist_);
}

inline const FRecord::Type& FRecord::type() const& noexcept
{
    return type_;
}

inline const unique_type& FRecord::unique() const& noexcept
{
    return unique_;
}

inline const unique_type& FRecord::cookie() const& noexcept
{
    return cookie_;
}

inline const DepUnit& FRecord::swunit() const& noexcept
{
    return swunit_;
}

inline const fun::string& FRecord::fsroot() const& noexcept
{
    return fsroot_;
}

inline const fun::vector<fun::string>& FRecord::fslist() const& noexcept
{
    return fslist_;
}

inline const fun::vector<PerUri>& FRecord::pulist() const& noexcept
{
    return pulist_;
}

inline const fun::string& FRecord::swname() const noexcept
{
    return swunit_.swname();
}

inline const Version& FRecord::version() const noexcept
{
    return swunit_.version();
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__FRECORD_H_
