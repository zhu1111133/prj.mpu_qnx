// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lib/cfg/model/policy_mock.h
/// @brief        Mock for Policy class in policy.h
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__POLICY_MOCK_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__POLICY_MOCK_H_

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

#include "ucm/lib/fun/string_view.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

#ifndef UCMS_GMOCK_TESTING

class Policy final : virtual protected ucm::mock::Sequence
{
public:
    explicit Policy(const UCMSFlatBuffer::Policy&) noexcept {}

    explicit Policy(lib::fun::string, uint32_t, bool, bool, bool, bool,
                    bool) noexcept
    {}

    Policy(Policy&&)      = default;
    Policy(const Policy&) = delete;

    Policy& operator=(Policy&&)      = delete;
    Policy& operator=(const Policy&) = delete;

    ~Policy() = default;

    lib::err::Error parse() const noexcept { return pop<lib::err::Error>(); }

    lib::fun::string_view name() const noexcept
    {
        return pop<lib::fun::string_view>();
    }

    uint32_t max_count() const noexcept { return pop<uint32_t>(); }

    bool action_type_install() const noexcept { return pop<bool>(); }

    bool action_type_update() const noexcept { return pop<bool>(); }

    bool action_type_remove() const noexcept { return pop<bool>(); }

    bool update_type_application() const noexcept { return pop<bool>(); }

    bool update_type_image() const noexcept { return pop<bool>(); }
};

#else

class Policy final
{
public:
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class Policy_Mock
    {
    public:
        MOCK_METHOD(lib::err::Error, parse, (), (const, noexcept));
        MOCK_METHOD(lib::fun::string_view, name, (), (const, noexcept));
        MOCK_METHOD(uint32_t, max_count, (), (const, noexcept));
        MOCK_METHOD(bool, action_type_install, (), (const, noexcept));
        MOCK_METHOD(bool, action_type_update, (), (const, noexcept));
        MOCK_METHOD(bool, action_type_remove, (), (const, noexcept));
        MOCK_METHOD(bool, update_type_application, (), (const, noexcept));
        MOCK_METHOD(bool, update_type_image, (), (const, noexcept));

        Policy_Mock()
        {
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, parse())
                .WillByDefault(
                    Return(lib::err::Error{lib::err::no_ara_error()}));
            ON_CALL(*this, name())
                .WillByDefault(Return(lib::fun::string_view{}));
            ON_CALL(*this, max_count()).WillByDefault(Return(0));
            ON_CALL(*this, action_type_install()).WillByDefault(Return(false));
            ON_CALL(*this, action_type_update()).WillByDefault(Return(false));
            ON_CALL(*this, action_type_remove()).WillByDefault(Return(false));
            ON_CALL(*this, update_type_application())
                .WillByDefault(Return(false));
            ON_CALL(*this, update_type_image()).WillByDefault(Return(false));
        }
    };

#pragma GCC diagnostic pop

    using Policy_NiceMock = ::testing::NiceMock<Policy_Mock>;
    using Policy_MockPtr  = std::unique_ptr<Policy_NiceMock>;
    static Policy_MockPtr Policy_mock;

    static void make_mock()
    {
        if (not Policy_mock) {
            Policy_mock = std::make_unique<Policy_NiceMock>();
        }
    }

    static Policy_Mock& mock() { return *Policy_mock; }

public:
    explicit Policy(const UCMSFlatBuffer::Policy&) noexcept {}

    explicit Policy(lib::fun::string, uint32_t, bool, bool, bool, bool,
                    bool) noexcept
    {
        make_mock();
    }

    Policy(Policy&&)      = default;
    Policy(const Policy&) = delete;

    Policy& operator=(Policy&&)      = delete;
    Policy& operator=(const Policy&) = delete;

    ~Policy() = default;

    lib::err::Error parse() const noexcept { return mock().parse(); }

    lib::fun::string_view name() const noexcept { return mock().name(); }

    uint32_t max_count() const noexcept { return mock().max_count(); }

    bool action_type_install() const noexcept
    {
        return mock().action_type_install();
    }

    bool action_type_update() const noexcept
    {
        return mock().action_type_update();
    }

    bool action_type_remove() const noexcept
    {
        return mock().action_type_remove();
    }

    bool update_type_application() const noexcept
    {
        return mock().update_type_application();
    }

    bool update_type_image() const noexcept
    {
        return mock().update_type_image();
    }
};

#endif

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_CFG__POLICY_MOCK_H_
