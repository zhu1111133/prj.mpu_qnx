//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/srecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       dsh8cob
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__SRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__SRECORD_H_

#include "ucm/lib/fun/vector.h"
#include <iostream>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/types.h"
#include "ucm/lib/swc/depunit.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {

class SRecord
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc__SRecord, CTor1);
#endif

public:
    explicit SRecord() = default;

    explicit SRecord(unique_type&& unique, DepUnit&& swunit,
                     astate_type&& astate,
                     aerror_type&& aerror) noexcept;

    explicit SRecord(unique_type unique, DepUnit&& swunit,
                     const astate_type& astate,
                     const aerror_type& aerror) noexcept;

    explicit SRecord(DepUnit&& swunit, astate_type&& astate,
                     aerror_type&& aerror) noexcept;

    explicit SRecord(DepUnit&& swunit, const astate_type& astate,
                     const aerror_type& aerror) noexcept;

    SRecord(SRecord&&)      = default;
    SRecord(SRecord const&) = default;

    SRecord& operator=(SRecord&&)      = default;
    SRecord& operator=(SRecord const&) = default;

    virtual ~SRecord() = default;

    /// @brief Get the DepUnit of the SRecord.
    /// @return A DepUnit object of the SRecord.
    DepUnit& swunit() & noexcept;

    /// @brief Get the Unique_type of the SRecord.
    /// @return unique_type of SRecord.
    unique_type& unique() & noexcept;

    /// @brief Get the AState of the SRecord.
    /// @return astate of SRecord.
    astate_type& astate() & noexcept;

    /// @brief Get the AError of the SRecord.
    /// @return aerror of SRecord.
    aerror_type& aerror() & noexcept;

    /// @brief Get the DepUnit of the SRecord.
    /// @return A DepUnit object of the SRecord.
    DepUnit swunit() && noexcept;

    /// @brief Get the Unique_type of the SRecord.
    /// @return unique_type of SRecord.
    unique_type unique() && noexcept;

    /// @brief Get the AState of the SRecord.
    /// @return astate of SRecord.
    astate_type astate() && noexcept;

    /// @brief Get the AError of the SRecord.
    /// @return aerror of SRecord.
    aerror_type aerror() && noexcept;

    /// @brief Get the DepUnit of the SRecord.
    /// @return A DepUnit object of the SRecord.
    const DepUnit& swunit() const& noexcept;

    /// @brief Get the Unique_type of the SRecord.
    /// @return unique_type of SRecord.
    const unique_type& unique() const& noexcept;

    /// @brief Get the AState of the SRecord.
    /// @return astate of SRecord.
    const astate_type& astate() const& noexcept;

    /// @brief Get the AError of the SRecord.
    /// @return aerror of SRecord.
    const aerror_type& aerror() const& noexcept;

    /// @brief Get the SWName of DepUnit of the SRecord.
    /// @return A String containing the SWName.
    const fun::string& swname() const noexcept;

    /// @brief Get the Version of DepUnit of the SRecord.
    /// @return A Version object containing the Version of the DepUnit.
    const Version& version() const noexcept;

protected:
    DepUnit swunit_{};
    unique_type unique_{};
    astate_type astate_{};
    aerror_type aerror_{};
};

std::ostream& operator<<(std::ostream& os, const SRecord& rec);

inline DepUnit& SRecord::swunit() & noexcept
{
    return swunit_;
}

inline unique_type& SRecord::unique() & noexcept
{
    return unique_;
}

inline astate_type& SRecord::astate() & noexcept
{
    return astate_;
}

inline aerror_type& SRecord::aerror() & noexcept
{
    return aerror_;
}

inline DepUnit SRecord::swunit() && noexcept
{
    return std::move(swunit_);
}

inline unique_type SRecord::unique() && noexcept
{
    return std::move(unique_);
}

inline astate_type SRecord::astate() && noexcept
{
    return std::move(astate_);
}

inline aerror_type SRecord::aerror() && noexcept
{
    return std::move(aerror_);
}

inline const unique_type& SRecord::unique() const& noexcept
{
    return unique_;
}

inline const DepUnit& SRecord::swunit() const& noexcept
{
    return swunit_;
}

inline const astate_type& SRecord::astate() const& noexcept
{
    return astate_;
}

inline const aerror_type& SRecord::aerror() const& noexcept
{
    return aerror_;
}

inline const fun::string& SRecord::swname() const noexcept
{
    return swunit_.swname();
}

inline const Version& SRecord::version() const noexcept
{
    return swunit_.version();
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__SRECORD_H_
