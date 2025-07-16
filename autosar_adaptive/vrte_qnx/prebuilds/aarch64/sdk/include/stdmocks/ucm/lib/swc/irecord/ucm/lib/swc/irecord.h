//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/swc/irecord/ucm/lib/swc/irecord.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__IRECORD_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__IRECORD_H_

#include "ucm/lib/fun/vector.h"
#include <iostream>

#include "ucm/mock/sequence.h"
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

class IRecord : virtual protected ucm::mock::Sequence
{

public:
    explicit IRecord() = default;

    // RULECHECKER_comment(1, 1, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
    explicit IRecord(unique_type&& unique, DepUnit&& depunit,
                     fun::vector<DepRule>&& deprules, SwcDes&& swcdes,
                     Category&& category) noexcept
        : unique_(std::move(unique))
        , swunit_(std::move(depunit))
        , deprules_(std::move(deprules))
        , swcdes_(std::move(swcdes))
        , category_(std::move(category))
    {
        pop<void>();
    }

    // RULECHECKER_comment(1, 1, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
    explicit IRecord(const unique_type& unique, DepUnit&& depunit,
                     fun::vector<DepRule>&& deprules, SwcDes&& swcdes) noexcept
        : IRecord(unique_type(unique), std::move(depunit), std::move(deprules),
                  std::move(swcdes), Category())
    {
        pop<void>();
    }

    explicit IRecord(DepUnit&& depunit, fun::vector<DepRule>&& deprules,
                     SwcDes&& swcdes) noexcept
        : IRecord(unique_type(0), std::move(depunit), std::move(deprules),
                  std::move(swcdes), Category())
    {
        pop<void>();
    }

    explicit IRecord(DepUnit&& depunit, fun::vector<DepRule>&& deprules,
                     SwcDes&& swcdes, Category&& category) noexcept
        : IRecord(unique_type(0), std::move(depunit), std::move(deprules),
                  std::move(swcdes), std::move(category))
    {
        pop<void>();
    }

    explicit IRecord(DepUnit&& depunit, SwcDes&& swcdes) noexcept
        : IRecord(unique_type(0), std::move(depunit), fun::vector<DepRule>({}),
                  std::move(swcdes), Category())
    {
        pop<void>();
    }

    IRecord(IRecord&&)      = default;
    IRecord(IRecord const&) = default;

    IRecord& operator=(IRecord&&)      = default;
    IRecord& operator=(IRecord const&) = default;

    virtual ~IRecord() = default;

    void set_unique(unique_type&&) noexcept(
        std::is_nothrow_move_constructible<unique_type>::value);

    void set_unique(const unique_type&) noexcept(
        std::is_nothrow_copy_constructible<unique_type>::value);

    DepUnit& swunit() & noexcept;
    unique_type& unique() & noexcept;
    fun::vector<DepRule>& deprules() & noexcept;

    DepUnit swunit() && noexcept;
    unique_type unique() && noexcept;
    fun::vector<DepRule> deprules() && noexcept;

    const DepUnit& swunit() const& noexcept;
    const unique_type& unique() const& noexcept;
    const fun::vector<DepRule>& deprules() const& noexcept;

    /// @brief Function returns SwC general information
    /// @param[out] SwcDes SwC description object
    SwcDes& swcdes() & noexcept;
    SwcDes swcdes() && noexcept;
    const SwcDes& swcdes() const& noexcept;

    const auto& swname() const noexcept;
    const auto& version() const noexcept;

    const Category& category() const noexcept { return pop<const Category&>(); }

    void category(Category&&) noexcept {}

protected:
    unique_type unique_{};
    DepUnit swunit_{};
    fun::vector<DepRule> deprules_{};
    SwcDes swcdes_{};
    Category category_{};
};

inline std::ostream& operator<<(std::ostream& os, const IRecord&)
{
    return os;
}

inline void IRecord::set_unique(unique_type&&) noexcept(
    std::is_nothrow_move_constructible<unique_type>::value)
{
    pop<void>();
}

inline void IRecord::set_unique(const unique_type&) noexcept(
    std::is_nothrow_copy_constructible<unique_type>::value)
{
    pop<void>();
}

inline unique_type& IRecord::unique() & noexcept
{
    return pop<unique_type&>();
}

inline DepUnit& IRecord::swunit() & noexcept
{
    return pop<DepUnit&>();
}

inline fun::vector<DepRule>& IRecord::deprules() & noexcept
{
    return pop<fun::vector<DepRule>&>();
}

inline DepUnit IRecord::swunit() && noexcept
{
    return pop<DepUnit>();
}

inline unique_type IRecord::unique() && noexcept
{
    return pop<unique_type>();
}

inline fun::vector<DepRule> IRecord::deprules() && noexcept
{
    return pop<fun::vector<DepRule>>();
}

inline const unique_type& IRecord::unique() const& noexcept
{
    return pop<unique_type const&>();
}

inline const DepUnit& IRecord::swunit() const& noexcept
{
    return pop<DepUnit const&>();
}

inline const fun::vector<DepRule>& IRecord::deprules() const& noexcept
{
    return pop<fun::vector<DepRule> const&>();
}

inline const auto& IRecord::swname() const noexcept
{
    return pop<fun::string const&>();
}

inline const auto& IRecord::version() const noexcept
{
    return pop<Version const&>();
}

inline SwcDes& IRecord::swcdes() & noexcept
{
    return pop<SwcDes&>();
}

inline SwcDes IRecord::swcdes() && noexcept
{
    return pop<SwcDes>();
}

inline const SwcDes& IRecord::swcdes() const& noexcept
{
    return pop<SwcDes const&>();
}

}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__IRECORD_H_
