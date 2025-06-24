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

/// @file         ucm/lib/cfg/table.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_CFG_TABLE_H_
#define UCM_AAP_LIBRARY_LIB_CFG_TABLE_H_

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

#include "ucm/lib/dev/image.h"
#include "ucm/lib/dev/device.h"
#include "ucm/lib/dev/memslot.h"
#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/cfg/model/model.h"
#include "ucm/lib/cfg/model/cmdline.h"
#include "ucm/lib/cfg/model/general.h"
#include "ucm/lib/fun/string.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

#ifndef UCMS_GMOCK_TESTING
class Table final : protected virtual mock::Sequence
{
public:
    explicit Table() = default;

    Table(Table&&)            = delete;
    Table& operator=(Table&&) = delete;

    Table(const Table&)            = delete;
    Table& operator=(const Table&) = delete;

    virtual ~Table() = default;

    void update(Model&&) noexcept(std::is_nothrow_move_assignable<Model>::value)
    {}

    const auto& valid() const noexcept { return pop<const bool&>(); }

    const auto& model() const noexcept { return pop<const Model&>(); }

    const auto& cmdline() const noexcept { return pop<const CmdLine&>(); }

    const General extended_settings_general() const noexcept
    {
        return pop<General>();
    }

    const lib::fun::vector<Policy>&
    ext_set_swc_category_policies() const noexcept
    {
        return pop<lib::fun::vector<Policy>&>();
    }
};
#else
class Table final
{
public:

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class Table_Mock
    {
    public:
        MOCK_METHOD(const bool&, valid, (), (const, noexcept));
        MOCK_METHOD(const Model&, model, (), (const, noexcept));
        MOCK_METHOD(const CmdLine&, cmdline, (), (const, noexcept));
        MOCK_METHOD(General, extended_settings_general, (), (const, noexcept));
        MOCK_METHOD(const lib::fun::vector<Policy>&,
                    ext_set_swc_category_policies, (), (const, noexcept));

        Table_Mock()
        {
            using testing::ByMove;
            using testing::Return;
            using testing::ReturnRef;
            ON_CALL(*this, valid()).WillByDefault(ReturnRef(valid_));
            ON_CALL(*this, model()).WillByDefault(ReturnRef(model_));
            ON_CALL(*this, cmdline()).WillByDefault(ReturnRef(cmd_line));
            ON_CALL(*this, extended_settings_general())
                .WillByDefault(
                    Return(ByMove(General{UCMSFlatBuffer::General{}})));
            ON_CALL(*this, ext_set_swc_category_policies())
                .WillByDefault(ReturnRef(policies_));
        }

    private:
        bool valid_{true};

        Model model_{};
        CmdLine cmd_line{};
        lib::fun::vector<Policy> policies_{};
    };

#pragma GCC diagnostic pop

    using Table_NiceMock = ::testing::NiceMock<Table_Mock>;
    using Table_MockPtr  = std::unique_ptr<Table_NiceMock>;
    static Table_MockPtr Table_mock;

    static void make_mock()
    {
        if (not Table_mock) {
            Table_mock = std::make_unique<Table_NiceMock>();
        }
    }

    static Table_Mock& mock() { return *Table_mock; }

    explicit Table() { make_mock(); }

    Table(Table&&)            = delete;
    Table& operator=(Table&&) = delete;

    Table(const Table&)            = delete;
    Table& operator=(const Table&) = delete;

    virtual ~Table() = default;

    void update(Model&&) noexcept(std::is_nothrow_move_assignable<Model>::value)
    {}

    const bool& valid() const noexcept { return mock().valid(); }

    const Model& model() const noexcept { return mock().model(); }

    const CmdLine& cmdline() const noexcept { return mock().cmdline(); }

    const General extended_settings_general() const noexcept
    {
        return mock().extended_settings_general();
    }

    const lib::fun::vector<Policy>&
    ext_set_swc_category_policies() const noexcept
    {
        return mock().ext_set_swc_category_policies();
    }
};
#endif
}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_CFG_TABLE_H_
