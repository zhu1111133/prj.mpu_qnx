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

/// @file         ucm/lib/swc/version.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__VERSION_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__VERSION_H_

#include "ucm/lib/fun/string.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
#ifndef UCMS_GMOCK_TESTING
class Version final : virtual protected ucm::mock::Sequence
{
public:
    explicit Version() noexcept {}

    explicit Version(fun::string&&) noexcept {}

    explicit Version(const fun::string&) noexcept {}

    Version(Version&&)      = default;
    Version(Version const&) = default;

    Version& operator=(Version&&)      = default;
    Version& operator=(Version const&) = default;

    virtual ~Version() = default;

    static bool validate(const fun::string&) noexcept { return pop<bool>(); }
    const auto& get_token() const noexcept;
    const auto& get_token_ext() const noexcept;
    const auto& get_major() const noexcept;
    const auto& get_minor() const noexcept;
    const auto& get_patch() const noexcept;

    bool valid() const noexcept { return pop<bool>(); }
};

inline std::ostream& operator<<(std::ostream&, const Version&) noexcept
{
    return ucm::mock::Sequence::pop<std::ostream&>();
}

inline bool operator<(const Version&, const Version&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}
inline bool operator>(const Version&, const Version&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}
inline bool operator<=(const Version&, const Version&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}
inline bool operator>=(const Version&, const Version&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}
inline bool operator==(const Version&, const Version&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}
inline bool operator!=(const Version&, const Version&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}

inline const auto& Version::get_token() const noexcept
{
    return pop<fun::string const&>();
}

inline const auto& Version::get_token_ext() const noexcept
{
    return pop<fun::string const&>();
}

inline const auto& Version::get_major() const noexcept
{
    return pop<unsigned long const&>();
}

inline const auto& Version::get_minor() const noexcept
{
    return pop<unsigned long const&>();
}

inline const auto& Version::get_patch() const noexcept
{
    return pop<unsigned long const&>();
}
#else
class Version final
{
public:
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
    class Version_Mock
    {
    public:
        MOCK_METHOD(bool, validate, (), (const, noexcept));
        MOCK_METHOD(const fun::string&, get_token, (), (const, noexcept));
        MOCK_METHOD(const fun::string&, get_token_ext, (), (const, noexcept));
        MOCK_METHOD(const unsigned long&, get_major, (), (const, noexcept));
        MOCK_METHOD(const unsigned long&, get_minor, (), (const, noexcept));
        MOCK_METHOD(const unsigned long&, get_patch, (), (const, noexcept));
        MOCK_METHOD(bool, valid, (), (const, noexcept));
        MOCK_METHOD(bool, operator_eq, (), (noexcept));

        Version_Mock()
        {
            using ::testing::_;
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, validate()).WillByDefault(Return(true));
            ON_CALL(*this, get_token()).WillByDefault(ReturnRef(str_));
            ON_CALL(*this, get_token_ext()).WillByDefault(ReturnRef(str_));
            ON_CALL(*this, get_major()).WillByDefault(ReturnRef(ul_));
            ON_CALL(*this, get_minor()).WillByDefault(ReturnRef(ul_));
            ON_CALL(*this, get_patch()).WillByDefault(ReturnRef(ul_));
            ON_CALL(*this, valid()).WillByDefault(Return(true));
            ON_CALL(*this, operator_eq()).WillByDefault(Return(true));
        }

    private:
        fun::string str_{};
        unsigned long ul_{};
    };
#pragma GCC diagnostic pop

    using Version_NiceMock = ::testing::NiceMock<Version_Mock>;
    using Version_MockPtr  = std::unique_ptr<Version_NiceMock>;
    static Version_MockPtr Version_mock;

    static void make_mock()
    {
        if (not Version_mock) {
            Version_mock = std::make_unique<Version_NiceMock>();
        }
    }

    static Version_Mock& mock() { return *Version_mock; }

public:
    explicit Version() noexcept { make_mock(); }

    explicit Version(fun::string&&) noexcept { make_mock(); }

    explicit Version(const fun::string&) noexcept { make_mock(); }

    Version(Version&&)      = default;
    Version(Version const&) = default;

    Version& operator=(Version&&)      = default;
    Version& operator=(Version const&) = default;

    virtual ~Version() = default;

    static bool validate(const fun::string&) noexcept
    {
        return mock().validate();
    }
    const fun::string& get_token() const noexcept { return mock().get_token(); }
    const fun::string& get_token_ext() const noexcept
    {
        return mock().get_token_ext();
    }
    const unsigned long& get_major() const noexcept
    {
        return mock().get_major();
    }
    const unsigned long& get_minor() const noexcept
    {
        return mock().get_minor();
    }
    const unsigned long& get_patch() const noexcept
    {
        return mock().get_patch();
    }

    bool valid() const noexcept { return mock().valid(); }
};

inline bool operator==(const Version&, const Version&) noexcept
{
    return Version::mock().operator_eq();
}
inline bool operator!=(const Version&, const Version&) noexcept
{
    return not Version::mock().operator_eq();
}

#endif
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC__VERSION_H_
