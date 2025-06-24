// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lip/dev/device.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_DEV_DEVICE_H_
#define UCM_AAP_LIBRARY_LIB_DEV_DEVICE_H_

#include "ucm/lib/types.h"
#include "ucm/lib/utl/object_locker.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {
#ifndef UCMS_GMOCK_TESTING
template <typename T = char>
class DeviceTemplate final
    : public utl::ObjectLocker
    , virtual protected ucm::mock::Sequence
{

public:
    constexpr static const id_type devid_invalid = id_type_max;
    constexpr static const usize_type octsize_invalid =
        static_cast<usize_type>(ssize_type_max);
    constexpr static const usize_type blksize_invalid =
        static_cast<usize_type>(ssize_type_max);
    constexpr static const usize_type erasesz_invalid =
        static_cast<usize_type>(ssize_type_max);
    constexpr static const usize_type ioalign_invalid =
        static_cast<usize_type>(ssize_type_max);
    constexpr static const usize_type address_invalid =
        static_cast<usize_type>(ssize_type_max);

    constexpr static const id_type& invalid_devid() noexcept
    {
        return id_type_max;
    }

    struct Specs
    {
        bool ioexcl_{false};  // exclusive I/O access
        bool syncio_{false};  // O_SYNC
        bool wrerase_{false};
        fun::string node_{};                   // OS node for the device
        fun::string type_{};                   // DeviceTemplate type
        id_type devid_{devid_invalid};         // Unique device id
        usize_type octsize_{octsize_invalid};  // device size in bytes
        usize_type blksize_{blksize_invalid};  // device's block size
        usize_type erasesz_{erasesz_invalid};  // device erase block
        usize_type ioalign_{ioalign_invalid};  // device I/O align block
        usize_type address_{address_invalid};  // memory address
    };

    explicit DeviceTemplate(Specs&&) noexcept {}

    DeviceTemplate(const DeviceTemplate&)     = delete;
    DeviceTemplate(DeviceTemplate&&) noexcept = delete;

    DeviceTemplate& operator=(DeviceTemplate&&)      = delete;
    DeviceTemplate& operator=(const DeviceTemplate&) = delete;

    virtual ~DeviceTemplate() = default;

    const fun::string& node() const noexcept
    {
        return mock::Sequence::pop<fun::string const&>();
    }
    const fun::string& type() const noexcept
    {
        return mock::Sequence::pop<fun::string const&>();
    }
    const Specs& specs() const noexcept
    {
        return mock::Sequence::pop<Specs const&>();
    }
    const id_type& devid() const noexcept
    {
        return mock::Sequence::pop<id_type const&>();
    }
    const bool& ioexcl() const noexcept
    {
        return mock::Sequence::pop<bool const&>();
    }
    const bool& syncio() const noexcept
    {
        return mock::Sequence::pop<bool const&>();
    }
    const bool& wrerase() const noexcept
    {
        return mock::Sequence::pop<bool const&>();
    }
    const usize_type& octsize() const noexcept
    {
        return mock::Sequence::pop<usize_type const&>();
    }
    const usize_type& blksize() const noexcept
    {
        return mock::Sequence::pop<usize_type const&>();
    }
    const usize_type& erasesz() const noexcept
    {
        return mock::Sequence::pop<usize_type const&>();
    }
    const usize_type& ioalign() const noexcept
    {
        return mock::Sequence::pop<usize_type const&>();
    }
    const usize_type& address() const noexcept
    {
        return mock::Sequence::pop<usize_type const&>();
    }

    static lib::fun::Result<std::shared_ptr<DeviceTemplate>, lib::err::Error>
    create_shared_ptr(Specs&&) noexcept
    {
        using Result =
            lib::fun::Result<std::shared_ptr<DeviceTemplate>, lib::err::Error>;
        return pop<Result&&>();
    }
};

template <typename T>
constexpr id_type DeviceTemplate<T>::devid_invalid;
template <typename T>
constexpr usize_type DeviceTemplate<T>::octsize_invalid;
template <typename T>
constexpr usize_type DeviceTemplate<T>::blksize_invalid;
template <typename T>
constexpr usize_type DeviceTemplate<T>::erasesz_invalid;
template <typename T>
constexpr usize_type DeviceTemplate<T>::ioalign_invalid;
template <typename T>
constexpr usize_type DeviceTemplate<T>::address_invalid;

using Device = DeviceTemplate<char>;

#else

template <typename T = char>
class DeviceTemplate final : public utl::ObjectLocker
{

public:
    constexpr static const id_type devid_invalid = id_type_max;
    constexpr static const usize_type octsize_invalid =
        static_cast<usize_type>(ssize_type_max);
    constexpr static const usize_type blksize_invalid =
        static_cast<usize_type>(ssize_type_max);
    constexpr static const usize_type erasesz_invalid =
        static_cast<usize_type>(ssize_type_max);
    constexpr static const usize_type ioalign_invalid =
        static_cast<usize_type>(ssize_type_max);
    constexpr static const usize_type address_invalid =
        static_cast<usize_type>(ssize_type_max);

    constexpr static const id_type& invalid_devid() noexcept
    {
        return id_type_max;
    }

    struct Specs
    {
        bool ioexcl_{false};  // exclusive I/O access
        bool syncio_{false};  // O_SYNC
        bool wrerase_{false};
        fun::string node_{};                   // OS node for the device
        fun::string type_{};                   // DeviceTemplate type
        id_type devid_{devid_invalid};         // Unique device id
        usize_type octsize_{octsize_invalid};  // device size in bytes
        usize_type blksize_{blksize_invalid};  // device's block size
        usize_type erasesz_{erasesz_invalid};  // device erase block
        usize_type ioalign_{ioalign_invalid};  // device I/O align block
        usize_type address_{address_invalid};  // memory address
    };

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
    class Device_Mock
    {
    public:
        MOCK_METHOD(const fun::string&, node, (), (const, noexcept));
        MOCK_METHOD(const fun::string&, type, (), (const, noexcept));
        MOCK_METHOD(const Specs&, specs, (), (const, noexcept));
        MOCK_METHOD(const id_type&, devid, (), (const, noexcept));
        MOCK_METHOD(const bool&, ioexcl, (), (const, noexcept));
        MOCK_METHOD(const bool&, syncio, (), (const, noexcept));
        MOCK_METHOD(const bool&, wrerase, (), (const, noexcept));
        MOCK_METHOD(const usize_type&, octsize, (), (const, noexcept));
        MOCK_METHOD(const usize_type&, blksize, (), (const, noexcept));
        MOCK_METHOD(const usize_type&, erasesz, (), (const, noexcept));
        MOCK_METHOD(const usize_type&, ioalign, (), (const, noexcept));
        MOCK_METHOD(const usize_type&, address, (), (const, noexcept));
        MOCK_METHOD((lib::fun::Result<std::shared_ptr<DeviceTemplate>,
                                      lib::err::Error>),
                    create_shared_ptr, (), (noexcept));
        Device_Mock()
        {
            using ::testing::ByMove;
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, node()).WillByDefault(ReturnRef(sp_.node_));
            ON_CALL(*this, type()).WillByDefault(ReturnRef(sp_.type_));
            ON_CALL(*this, specs()).WillByDefault(ReturnRef(sp_));
            ON_CALL(*this, devid()).WillByDefault(ReturnRef(sp_.devid_));
            ON_CALL(*this, ioexcl()).WillByDefault(ReturnRef(sp_.ioexcl_));
            ON_CALL(*this, syncio()).WillByDefault(ReturnRef(sp_.syncio_));
            ON_CALL(*this, wrerase()).WillByDefault(ReturnRef(sp_.wrerase_));
            ON_CALL(*this, octsize()).WillByDefault(ReturnRef(sp_.octsize_));
            ON_CALL(*this, blksize()).WillByDefault(ReturnRef(sp_.blksize_));
            ON_CALL(*this, erasesz()).WillByDefault(ReturnRef(sp_.erasesz_));
            ON_CALL(*this, ioalign()).WillByDefault(ReturnRef(sp_.ioalign_));
            ON_CALL(*this, address()).WillByDefault(ReturnRef(sp_.address_));
            ON_CALL(*this, create_shared_ptr())
                .WillByDefault(Return(
                    ByMove(lib::fun::Result<std::shared_ptr<DeviceTemplate>,
                                            lib::err::Error>{
                        std::shared_ptr<DeviceTemplate>{}})));
        }

    private:
        Specs sp_{};
    };
#pragma GCC diagnostic pop
    using Device_NiceMock = ::testing::NiceMock<Device_Mock>;
    using Device_MockPtr  = std::unique_ptr<Device_NiceMock>;
    static Device_MockPtr Device_mock;

    static void make_mock()
    {
        if (not Device_mock) {
            Device_mock = std::make_unique<Device_NiceMock>();
        }
    }

    static Device_Mock& mock() { return *Device_mock; }

    explicit DeviceTemplate(Specs&&) noexcept { make_mock(); }

    DeviceTemplate(const DeviceTemplate&)     = delete;
    DeviceTemplate(DeviceTemplate&&) noexcept = delete;

    DeviceTemplate& operator=(DeviceTemplate&&)      = delete;
    DeviceTemplate& operator=(const DeviceTemplate&) = delete;

    virtual ~DeviceTemplate() = default;

    const fun::string& node() const noexcept { return mock().node(); }
    const fun::string& type() const noexcept { return mock().type(); }
    const Specs& specs() const noexcept { return mock().specs(); }
    const id_type& devid() const noexcept { return mock().devid(); }
    const bool& ioexcl() const noexcept { return mock().ioexcl(); }
    const bool& syncio() const noexcept { return mock().syncio(); }
    const bool& wrerase() const noexcept { return mock().wrerase(); }
    const usize_type& octsize() const noexcept { return mock().octsize(); }
    const usize_type& blksize() const noexcept { return mock().blksize(); }
    const usize_type& erasesz() const noexcept { return mock().erasesz(); }
    const usize_type& ioalign() const noexcept { return mock().ioalign(); }
    const usize_type& address() const noexcept { return mock().address(); }

    static lib::fun::Result<std::shared_ptr<DeviceTemplate>, lib::err::Error>
    create_shared_ptr(Specs&&) noexcept
    {
        return mock().create_shared_ptr();
    }
};

template <typename T>
constexpr id_type DeviceTemplate<T>::devid_invalid;
template <typename T>
constexpr usize_type DeviceTemplate<T>::octsize_invalid;
template <typename T>
constexpr usize_type DeviceTemplate<T>::blksize_invalid;
template <typename T>
constexpr usize_type DeviceTemplate<T>::erasesz_invalid;
template <typename T>
constexpr usize_type DeviceTemplate<T>::ioalign_invalid;
template <typename T>
constexpr usize_type DeviceTemplate<T>::address_invalid;

using Device = DeviceTemplate<char>;

#endif

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_DEV_DEVICE_H_
