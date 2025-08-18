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

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/utl/object_locker.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {

/// @brief An abstract description of a memory device.
/// The needed parameters of the device are described here, but no assumptions
/// about the device type are made. This is left to the back-end driver (more
/// over a device could be accessed by various means).
///
/// At the moment there are two unique keys - devid_ and node_. Since the
/// lookup table in TargetDB uses RB-trees this should lead to lower memory
/// footprint and faster searches
class Device final : public utl::ObjectLocker
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_dev_Device, CTor);
#endif

public:
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const id_type devid_invalid{id_type_max};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const usize_type octsize_invalid{
        static_cast<usize_type>(ssize_type_max)};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const usize_type blksize_invalid{
        static_cast<usize_type>(ssize_type_max)};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const usize_type erasesz_invalid{
        static_cast<usize_type>(ssize_type_max)};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const usize_type ioalign_invalid{
        static_cast<usize_type>(ssize_type_max)};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const usize_type address_invalid{
        static_cast<usize_type>(ssize_type_max)};

    constexpr static const id_type& invalid_devid() noexcept
    {
        return devid_invalid;
    }

    /// ioexcl_     : Exclusive access to the device
    ///     ioexcl_ == true  : Exclusive access
    ///     ioexcl_ == false : Concurrent access (kernel arbitrates)
    /// syncio_     : sync(2) after every write
    ///     syncio_ == true  : Sync after every write
    ///     syncio_ == false : Do not sync automatically
    /// wrerase_    : Whether to erase before writing each sector
    ///     wrerase_ == true  : Erase before each write
    ///     wrerase_ == false : Erase the whole image first
    struct Specs
    {
        bool ioexcl_{false};  // exclusive I/O access
        bool syncio_{false};  // O_SYNC
        bool wrerase_{false};
        fun::string node_{};                   // OS node for the device
        fun::string type_{};                   // Device type
        id_type devid_{devid_invalid};         // Unique device id
        usize_type octsize_{octsize_invalid};  // device size in bytes
        usize_type blksize_{blksize_invalid};  // device's block size
        usize_type erasesz_{erasesz_invalid};  // device erase block
        usize_type ioalign_{ioalign_invalid};  // device I/O align block
        usize_type address_{address_invalid};  // memory address
    };

    // copy semantics
    Device(const Device&)            = delete;
    Device& operator=(const Device&) = delete;

    // move semantic
    Device(Device&&) noexcept   = delete;
    Device& operator=(Device&&) = delete;

    virtual ~Device() = default;

    const fun::string& node() const noexcept;
    const fun::string& type() const noexcept;
    const Specs& specs() const noexcept;
    const id_type& devid() const noexcept;
    const bool& ioexcl() const noexcept;
    const bool& syncio() const noexcept;
    const bool& wrerase() const noexcept;
    const usize_type& octsize() const noexcept;
    const usize_type& blksize() const noexcept;
    const usize_type& erasesz() const noexcept;
    const usize_type& ioalign() const noexcept;
    const usize_type& address() const noexcept;

    static lib::fun::Result<std::shared_ptr<Device>, lib::err::Error>
    create_shared_ptr(Specs&& specs) noexcept;

private:
    Specs specs_;
    explicit Device(Specs&& specs) noexcept;
    static lib::err::Error check_specs(Specs& specs) noexcept;
};

inline const fun::string& Device::node() const noexcept
{
    return specs_.node_;
}

inline const fun::string& Device::type() const noexcept
{
    return specs_.type_;
}

inline const Device::Specs& Device::specs() const noexcept
{
    return specs_;
}

inline const id_type& Device::devid() const noexcept
{
    return specs_.devid_;
}

inline const bool& Device::ioexcl() const noexcept
{
    return specs_.ioexcl_;
}

inline const bool& Device::syncio() const noexcept
{
    return specs_.syncio_;
}

inline const bool& Device::wrerase() const noexcept
{
    return specs_.wrerase_;
}

inline const usize_type& Device::octsize() const noexcept
{
    return specs_.octsize_;
}

inline const usize_type& Device::blksize() const noexcept
{
    return specs_.blksize_;
}

inline const usize_type& Device::erasesz() const noexcept
{
    return specs_.erasesz_;
}

inline const usize_type& Device::ioalign() const noexcept
{
    return specs_.ioalign_;
}

inline const usize_type& Device::address() const noexcept
{
    return specs_.address_;
}

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_DEV_DEVICE_H_
