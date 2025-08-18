//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/cfg/table.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_CFG_TABLE_H_
#define UCM_AAP_LIBRARY_LIB_CFG_TABLE_H_

#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/dev/image.h"
#include "ucm/lib/dev/device.h"
#include "ucm/lib/dev/memslot.h"
#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/cfg/types.h"
#include "ucm/lib/cfg/model/model.h"
#include "ucm/lib/cfg/model/cmdline.h"
#include "ucm/lib/cfg/model/general.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/cfg/model/policy.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

class Table final
{
public:
    explicit Table() noexcept;

    Table(Table&&)            = delete;
    Table& operator=(Table&&) = delete;

    Table(const Table&)            = delete;
    Table& operator=(const Table&) = delete;

    ~Table() = default;

    void update(Model&& newone) noexcept;

    const bool& valid() const noexcept;
    const Model& model() const noexcept;

    const General extended_settings_general() const noexcept;

    const lib::fun::vector<Policy>&
    ext_set_swc_category_policies() const noexcept;

private:
    bool valid_{false};
    Model model_{};
    lib::fun::vector<Policy> swc_category_policies_{};

    void load_swc_category_policies() noexcept;
};

inline const bool& Table::valid() const noexcept
{
    return valid_;
}

inline const Model& Table::model() const noexcept
{
    return model_;
}

inline const General Table::extended_settings_general() const noexcept
{
    return model_.extended_settings().general();
}

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_CFG_TABLE_H_
