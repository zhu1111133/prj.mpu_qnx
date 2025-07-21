//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/dev/memslot.h
/// @brief
/// @copyright    Robert Bosch GmbH 2019
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_DEV_MEMSLOT_H_
#define UCM_AAP_LIBRARY_LIB_DEV_MEMSLOT_H_

#include <memory>

#include "ucm/lib/fun/string.h"
#include "ucm/lib/types.h"
#include "ucm/lib/utl/object_locker.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/dev/associated_device.h"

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
class MemSlot final
    : public utl::ObjectLocker
    , virtual protected ucm::mock::Sequence
{

public:
    using AssociatedDevicesList = lib::fun::vector<AssociatedDevice>;

    constexpr static const usize_type maxsize_invalid =
        static_cast<usize_type>(usize_type_max);
    constexpr static const usize_type address_invalid =
        static_cast<usize_type>(usize_type_max);

    using PartitionType = ::UCMSFlatBuffer::PartitionEnum;

    struct Specs
    {
        PartitionType partition_type_{PartitionType::PartitionEnum_A};
        usize_type address_{address_invalid};  // address on device
    };

    // copy semantics
    MemSlot(const MemSlot&)            = delete;
    MemSlot& operator=(const MemSlot&) = delete;

    // move semantic
    MemSlot(MemSlot&&) noexcept   = delete;
    MemSlot& operator=(MemSlot&&) = delete;

    // UTs need to access the constructor (private in real class)
    MemSlot(Specs&&) noexcept {}

    virtual ~MemSlot() = default;

    template <typename _T = std::size_t>
    static _T type_as_index(PartitionType partition_type) noexcept
    {
        return static_cast<_T>(partition_type);
    }

    static lib::fun::Result<const char*, lib::err::Error>
    partition_type_as_string(PartitionType) noexcept
    {
        using Result = lib::fun::Result<const char*, lib::err::Error>;
        return pop<Result&&>();
    }

    static lib::fun::Result<PartitionType, lib::err::Error>
    string_as_partition_type(const fun::string&) noexcept
    {
        using Result = lib::fun::Result<PartitionType, lib::err::Error>;
        return pop<Result&&>();
    }

    static fun::string print(const MemSlot*) noexcept
    {
        return pop<fun::string>();
    }

    static lib::fun::Result<std::shared_ptr<MemSlot>, lib::err::Error>
    create_shared_ptr(Specs&&) noexcept
    {
        using Result =
            lib::fun::Result<std::shared_ptr<MemSlot>, lib::err::Error>;
        return pop<Result&&>();
    }

    const PartitionType& partition_type() const noexcept
    {
        return mock::Sequence::pop<PartitionType const&>();
    }
    const Specs& specs() const noexcept
    {
        return mock::Sequence::pop<Specs const&>();
    }
    const usize_type& address() const noexcept
    {
        return mock::Sequence::pop<usize_type const&>();
    }

    void set_partition_type_active() noexcept;
    void set_partition_type_standby() noexcept;

    void add_associated_device(AssociatedDevice&&) noexcept {};

    const MemSlot::AssociatedDevicesList& associated_devices() const noexcept
    {
        return pop<const MemSlot::AssociatedDevicesList&>();
    };
};
#else

class MemSlot final : public utl::ObjectLocker
{
public:
    using AssociatedDevicesList = lib::fun::vector<AssociatedDevice>;

    constexpr static const usize_type maxsize_invalid =
        static_cast<usize_type>(usize_type_max);
    constexpr static const usize_type address_invalid =
        static_cast<usize_type>(usize_type_max);

    using PartitionType = ::UCMSFlatBuffer::PartitionEnum;

    struct Specs
    {
        PartitionType partition_type_{PartitionType::PartitionEnum_A};
        usize_type address_{address_invalid};  // address on device
    };

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class MemSlot_Mock
    {
    public:
        MOCK_METHOD((std::size_t), type_as_index, (), (const, noexcept));
        MOCK_METHOD((lib::fun::Result<const char*, lib::err::Error>),
                    partition_type_as_string, (), (const, noexcept));
        MOCK_METHOD((lib::fun::Result<PartitionType, lib::err::Error>),
                    string_as_partition_type, (), (const, noexcept));
        MOCK_METHOD(fun::string, print, (), (const, noexcept));
        MOCK_METHOD(
            (lib::fun::Result<std::shared_ptr<MemSlot>, lib::err::Error>),
            create_shared_ptr, (), (const, noexcept));
        MOCK_METHOD(const PartitionType&, partition_type, (),
                    (const, noexcept));
        MOCK_METHOD(const Specs&, specs, (), (const, noexcept));
        MOCK_METHOD(const usize_type&, address, (), (const, noexcept));
        MOCK_METHOD((const MemSlot::AssociatedDevicesList&), associated_devices,
                    (), (const, noexcept));

        MemSlot_Mock()
        {
            using ::testing::ByMove;
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, type_as_index()).WillByDefault(Return(0));
            ON_CALL(*this, partition_type_as_string())
                .WillByDefault(
                    Return(lib::fun::Result<const char*, lib::err::Error>{""}));
            ON_CALL(*this, string_as_partition_type())
                .WillByDefault(
                    Return(lib::fun::Result<PartitionType, lib::err::Error>{
                        UCMSFlatBuffer::PartitionEnum_A}));
            ON_CALL(*this, print()).WillByDefault(Return(fun::string{}));
            ON_CALL(*this, create_shared_ptr())
                .WillByDefault(
                    Return(ByMove(lib::fun::Result<std::shared_ptr<MemSlot>,
                                                   lib::err::Error>{})));
            ON_CALL(*this, partition_type())
                .WillByDefault(ReturnRef(sp_.partition_type_));
            ON_CALL(*this, specs()).WillByDefault(ReturnRef(sp_));
            ON_CALL(*this, address()).WillByDefault(ReturnRef(sp_.address_));
            ON_CALL(*this, associated_devices()).WillByDefault(ReturnRef(adl_));
        }

    private:
        Specs sp_{};
        MemSlot::AssociatedDevicesList adl_{};
    };
#pragma GCC diagnostic pop
    using MemSlot_NiceMock = ::testing::NiceMock<MemSlot_Mock>;
    using MemSlot_MockPtr  = std::unique_ptr<MemSlot_NiceMock>;
    static MemSlot_MockPtr MemSlot_mock;

    static void make_mock()
    {
        if (not MemSlot_mock) {
            MemSlot_mock = std::make_unique<MemSlot_NiceMock>();
        }
    }

    static MemSlot_Mock& mock() { return *MemSlot_mock; }

    // copy semantics
    MemSlot(const MemSlot&)            = delete;
    MemSlot& operator=(const MemSlot&) = delete;

    // move semantic
    MemSlot(MemSlot&&) noexcept   = delete;
    MemSlot& operator=(MemSlot&&) = delete;

    // UTs need to access the constructor (private in real class)
    MemSlot(Specs&&) noexcept { make_mock(); }

    virtual ~MemSlot() = default;

    template <typename _T = std::size_t>
    static _T type_as_index(PartitionType partition_type) noexcept
    {
        return mock().type_as_index();
    }

    static lib::fun::Result<const char*, lib::err::Error>
    partition_type_as_string(PartitionType) noexcept
    {
        return mock().partition_type_as_string();
    }

    static lib::fun::Result<PartitionType, lib::err::Error>
    string_as_partition_type(const fun::string&) noexcept
    {
        return mock().string_as_partition_type();
    }

    static fun::string print(const MemSlot*) noexcept { return mock().print(); }

    static lib::fun::Result<std::shared_ptr<MemSlot>, lib::err::Error>
    create_shared_ptr(Specs&&) noexcept
    {
        return mock().create_shared_ptr();
    }

    const PartitionType& partition_type() const noexcept
    {
        return mock().partition_type();
    }
    const Specs& specs() const noexcept { return mock().specs(); }
    const usize_type& address() const noexcept { return mock().address(); }

    const MemSlot::AssociatedDevicesList& associated_devices() const noexcept
    {
        return mock().associated_devices();
    }

    void set_partition_type_active() noexcept {}
    void set_partition_type_standby() noexcept {}
    void add_associated_device(AssociatedDevice&&) noexcept {}
};

#endif

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_DEV_MEMSLOT_H_
