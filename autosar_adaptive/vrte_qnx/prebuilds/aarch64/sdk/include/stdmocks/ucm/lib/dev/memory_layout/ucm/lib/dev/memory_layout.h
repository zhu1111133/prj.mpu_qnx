//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/dev/memory_layout.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_DEV_MEMORY_LAYOUT_H_
#define UCM_AAP_LIBRARY_LIB_DEV_MEMORY_LAYOUT_H_

#include <map>
#include <mutex>
#include "ucm/lib/fun/vector.h"
#include <memory>
#include <unordered_map>

#include "ucm/mock/sequence.h"
#include "ucm/lib/types.h"
#include "ucm/lib/dev/image.h"
#include "ucm/lib/dev/device.h"
#include "ucm/lib/dev/memslot.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {

class MemoryLayout final : virtual protected ucm::mock::Sequence
{

public:
    MemoryLayout() = default;

    // copy semantics
    MemoryLayout(const MemoryLayout&)            = delete;
    MemoryLayout& operator=(const MemoryLayout&) = delete;

    // move semantic
    MemoryLayout(MemoryLayout&&)            = delete;
    MemoryLayout& operator=(MemoryLayout&&) = delete;

    ~MemoryLayout() = default;

    lib::err::Error add_image(const lib::cfg::Image&) noexcept
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error add_device(Device::Specs&&) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error add_images(const lib::cfg::ImagesList&) noexcept
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error add_devices(fun::vector<Device::Specs>&&) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error image_slots_lock(fun::vector<MemSlot::Specs>&&)
    {
        return pop<lib::err::Error>();
    }

    lib::fun::Result<std::shared_ptr<Image>, lib::err::Error>
    image_byname(const fun::string&) noexcept
    {
        using Result =
            lib::fun::Result<std::shared_ptr<Image>, lib::err::Error>;
        return pop<Result&&>();
    }
    lib::fun::Result<std::shared_ptr<Device>, lib::err::Error>
    device_byname(const fun::string&) noexcept
    {
        using Result =
            lib::fun::Result<std::shared_ptr<Device>, lib::err::Error>;
        return pop<Result&&>();
    }

    lib::fun::Result<std::shared_ptr<Image>, lib::err::Error>
    image_byid(id_type) noexcept
    {
        using Result =
            lib::fun::Result<std::shared_ptr<Image>, lib::err::Error>;
        return pop<Result&&>();
    }

    lib::fun::Result<std::shared_ptr<Device>, lib::err::Error>
    device_byid(id_type) noexcept
    {
        using Result =
            lib::fun::Result<std::shared_ptr<Device>, lib::err::Error>;
        return pop<Result&&>();
    }

    lib::fun::Result<std::shared_ptr<MemSlot>, lib::err::Error>
    memslot_byid(id_type) noexcept
    {
        using Result =
            lib::fun::Result<std::shared_ptr<MemSlot>, lib::err::Error>;
        return pop<Result&&>();
    }

    fun::vector<Image::Specs> image_list(void)
    {
        return pop<fun::vector<Image::Specs>>();
    }
};

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_DEV_MEMORY_LAYOUT_H_
