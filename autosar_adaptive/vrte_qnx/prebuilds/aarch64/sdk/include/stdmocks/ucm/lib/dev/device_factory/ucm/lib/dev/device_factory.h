//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/dev/device_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_DEV__DEVICE_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_DEV__DEVICE_FACTORY_H_

#include "ucm/lib/dev/posix.h"
#include "ucm/mock/sequence.h"
#include "ucm/lib/dev/image.h"
#include "ucm/lib/dev/device.h"
#include "ucm/lib/dev/memslot.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {

class DeviceFactory : virtual protected ucm::mock::Sequence
{
protected:
    explicit DeviceFactory(const fun::string&, const fun::string,
                           const bool match_with_regexp  = false,
                           const bool is_ipc_dev_factory = false)
    {
        (void)(match_with_regexp);
        (void)(is_ipc_dev_factory);
    }
    fun::string type_{};
    fun::string node_{};
    static constexpr uint8_t matchlen_shift_val_ = 16;
    bool match_with_regexp_{};
    bool is_ipc_dev_factory_{};

    inline size_t match_quality(size_t, size_t) const noexcept;
    virtual size_t regexp_matchlen(const fun::string) { return pop<size_t>(); }

public:
    using posix_dev_uptr_res_t =
        lib::fun::Result<std::unique_ptr<Posix>, lib::err::Error>;
    DeviceFactory(DeviceFactory&&)      = default;
    DeviceFactory(const DeviceFactory&) = default;

    DeviceFactory& operator=(DeviceFactory&&)      = default;
    DeviceFactory& operator=(const DeviceFactory&) = default;

    virtual ~DeviceFactory() = default;

    /// Create an instance of the Device class with the given specs
    /// @param specs Device specification
    /// @return Unique pointer to the Device class
    virtual posix_dev_uptr_res_t
    create(const lib::dev::Device::Specs&, usize_type, usize_type) = 0;

    /// Checks if the given type and node are supported
    /// @param type Type of the device
    /// @param node Node of the device
    /// @param matchlen Return the length of the match to identify the most
    /// specific Device class
    /// @return If the type and node are supported
    virtual bool is_supported(const fun::string&, const fun::string&,
                              const fun::string&, size_t&) const noexcept
    {
        return pop<bool>();
    }

    /// Get the device type
    /// @return The device type
    virtual const fun::string& type() const noexcept
    {
        return pop<const fun::string&>();
    }

    /// Get the node type
    /// @return The device node
    virtual const fun::string& node() const noexcept
    {
        return pop<const fun::string&>();
    }

    /// Get the node type
    /// @return The device node
    virtual bool is_ipc_dev_factory() const noexcept { return pop<bool>(); }

    virtual const lib::fun::string ipc_params() const noexcept = 0;
};

inline size_t DeviceFactory::match_quality(size_t, size_t) const noexcept
{
    return pop<size_t>();
}

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_DEV__DEVICE_FACTORY_H_
