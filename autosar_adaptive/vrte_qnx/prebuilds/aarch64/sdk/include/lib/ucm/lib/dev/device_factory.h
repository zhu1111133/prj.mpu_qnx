//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/dev/device_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_DEV__DEVICE_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_DEV__DEVICE_FACTORY_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/dev/posix.h"
#include "ucm/lib/dev/image.h"
#include "ucm/lib/dev/device.h"
#include "ucm/lib/dev/memslot.h"
#include "ucm/lib/fun/string_view.h"

#include <memory>

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {

/// @brief This is an interface for Device Factories
///
/// Device Factories produce Device objects for their supported device types
/// and device nodes
class DeviceFactory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_dev__DeviceFactory, CTor);
#endif

protected:
    explicit DeviceFactory(const fun::string& type, const fun::string node,
                           const bool match_with_regexp  = false,
                           const bool is_ipc_dev_factory = false);
    fun::string type_;
    fun::string node_;
    static constexpr uint8_t matchlen_shift_val_{16U};
    bool match_with_regexp_;
    bool is_ipc_dev_factory_;

    inline size_t
    match_quality(size_t type_match_len, size_t node_match_len) const noexcept;
    virtual size_t regexp_matchlen(const fun::string regexp) const noexcept;

public:
    using posix_dev_uptr_res_t =
        lib::fun::Result<std::unique_ptr<Posix>, lib::err::Error>;
    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    DeviceFactory(DeviceFactory&&)      = default;
    DeviceFactory(const DeviceFactory&) = default;

    DeviceFactory& operator=(DeviceFactory&&)      = default;
    DeviceFactory& operator=(const DeviceFactory&) = default;

    virtual ~DeviceFactory() = default;

    /// Create an instance of the Device class with the given specs
    /// @param specs Device specification
    /// @return Unique pointer to the Device class
    virtual posix_dev_uptr_res_t
    create(const lib::dev::Device::Specs& dev_specs, usize_type datasize,
           usize_type offset) = 0;

    /// Checks if the given type and node are supported
    /// @param type Type of the device
    /// @param node Node of the device
    /// @param matchlen Return the length of the match to identify the most
    /// specific Device class
    /// @return If the type and node are supported
    virtual bool is_supported(const fun::string& type, const fun::string& node,
                              const fun::string& ipc_prms,
                              size_t& matchquality) const noexcept;

    /// Get the device type
    /// @return The device type
    virtual const fun::string& type() const noexcept;

    /// Get the node type
    /// @return The device node
    virtual const fun::string& node() const noexcept;

    /// Get the node type
    /// @return The device node
    virtual bool is_ipc_dev_factory() const noexcept;

    virtual const lib::fun::string ipc_params() const noexcept = 0;
};

inline size_t DeviceFactory::match_quality(size_t type_match_len,
                                           size_t node_match_len) const noexcept
{
    size_t ret{0U};
    static_cast<void>(lib::fun::add_overflow(
        type_match_len << matchlen_shift_val_, node_match_len, &ret));
    return ret;
}

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_DEV__DEVICE_FACTORY_H_
