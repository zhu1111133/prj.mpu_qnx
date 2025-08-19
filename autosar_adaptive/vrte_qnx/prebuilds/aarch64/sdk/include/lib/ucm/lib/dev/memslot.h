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

#include "ucm/lib/fun/string.h"
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/utl/object_locker.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/dev/associated_device.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {

/// @brief The class describes a placeholder for a image.
/// A MemSlot is an placeholder on a memory device, slot is capable of
/// holding exactly one image. The MemSlot is unaware what image is - it
/// knows only part of which device it is, and eventually its size and location
/// within the memory device, if they have meaning for the particular case.
///
/// Each slot has a slot unique id (\ref suid_) for a lookup and reference key.
/// The slot unique id must be unique for all of the TargetProviders
class MemSlot final : public utl::ObjectLocker
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_dev_Memslot, CTor);
    FRIEND_TEST(Test_ucm_lib_dev_Memslot, Print);
    FRIEND_TEST(Test_ucm_lib_dev_Memslot, SetType);
    FRIEND_TEST(Test_ucm_lib_dev_Memslot, TypeAsIndex);
    FRIEND_TEST(Test_ucm_lib_dev_Memslot, TypeAsString);
    FRIEND_TEST(Test_ucm_lib_dev_Memslot, StringAsType);
#endif

public:
    using AssociatedDevicesList = lib::fun::vector<AssociatedDevice>;

    // RULECHECKER_comment(2, 1, check_single_use_pod_variable, "AZB-67010 - The constexpr variable and does not increase program computations", false);
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const usize_type maxsize_invalid{
        static_cast<usize_type>(usize_type_max)};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const usize_type address_invalid{
        static_cast<usize_type>(usize_type_max)};

    using PartitionType = ::UCMSFlatBuffer::PartitionEnum;

    struct Specs
    {
        PartitionType partition_type_{PartitionType::PartitionEnum_B};
        usize_type address_{address_invalid};  // address on device
    };

    // copy semantics
    MemSlot(const MemSlot&)            = delete;
    MemSlot& operator=(const MemSlot&) = delete;

    // move semantic
    MemSlot(MemSlot&&) noexcept   = delete;
    MemSlot& operator=(MemSlot&&) = delete;

    virtual ~MemSlot() = default;

    template <typename _T = std::size_t>
    static _T type_as_index(PartitionType partition_type) noexcept
    {
        return static_cast<_T>(partition_type);
    }

    static lib::fun::Result<const char*, lib::err::Error>
    partition_type_as_string(PartitionType partition_type) noexcept;

    static lib::fun::Result<PartitionType, lib::err::Error>
    string_as_partition_type(const fun::string& partition_type) noexcept;

    static fun::string print(const MemSlot* slot) noexcept;

    static lib::fun::Result<std::shared_ptr<MemSlot>, lib::err::Error>
    create_shared_ptr(Specs&& specs) noexcept;

    const PartitionType& partition_type() const noexcept;
    const Specs& specs() const noexcept;
    const usize_type& address() const noexcept;

    void set_partition_type_active() noexcept;
    void set_partition_type_standby() noexcept;

    void add_associated_device(AssociatedDevice&& assoc_device) noexcept;

    const MemSlot::AssociatedDevicesList& associated_devices() const noexcept;

    bool is_active_partition() const noexcept;

private:
    Specs specs_;
    AssociatedDevicesList assoc_devices_{};
    explicit MemSlot(Specs&& specs) noexcept;
    static lib::err::Error check_specs(Specs& specs) noexcept;
};

inline const usize_type& MemSlot::address() const noexcept
{
    return specs_.address_;
}

inline const MemSlot::PartitionType& MemSlot::partition_type() const noexcept
{
    return specs_.partition_type_;
}

inline const MemSlot::Specs& MemSlot::specs() const noexcept
{
    return specs_;
}

inline void MemSlot::set_partition_type_active() noexcept
{
    specs_.partition_type_ = PartitionType::PartitionEnum_A;
}

inline void MemSlot::set_partition_type_standby() noexcept
{
    specs_.partition_type_ = PartitionType::PartitionEnum_B;
}

inline const MemSlot::AssociatedDevicesList&
MemSlot::associated_devices() const noexcept
{
    return assoc_devices_;
}

inline bool MemSlot::is_active_partition() const noexcept
{
    return (partition_type() == PartitionType::PartitionEnum_A);
}
}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_DEV_MEMSLOT_H_
