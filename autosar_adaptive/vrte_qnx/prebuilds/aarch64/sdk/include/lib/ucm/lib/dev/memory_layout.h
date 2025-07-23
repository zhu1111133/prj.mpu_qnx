//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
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

#include <mutex>
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/fun/map.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/dev/image.h"
#include "ucm/lib/dev/device.h"
#include "ucm/lib/cfg/model/images_list.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {

class MemoryLayout final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddImage_Success);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddImage_DuplicateById);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddImage_DuplicateByName);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddImage_LockedById);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddImage_LockedByName);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddImage_CreateFailed);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddImage_AddMemslotsFailed);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddMemslots_Success);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddMemslots_Success2);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddMemslots_CreateMemslotFailed);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout,
                AddMemslots_CreateAssociatedDeviceFailed);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout,
                AddMemslots_AddAssociatedDeviceFailed);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, RetrieveImageByName_Success);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, RetrieveImageByName_NotFound);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, RetrieveImageByName_Locked);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, RetrieveImageById_Success);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, RetrieveImageById_NotFound);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, RetrieveImageById_Locked);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddDevice_Success);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddDevice_DuplicateById);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddDevice_DuplicateByName);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddDevice_InvalidState);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddDevice_CreateFailed);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddDevices_Success);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, AddDevices_Failure);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, RetrieveDeviceByName_Success);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, RetrieveDeviceByName_NotFound);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, RetrieveDeviceByName_Locked);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, RetrieveDeviceById_Success);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, RetrieveDeviceById_NotFound);
    FRIEND_TEST(Test_ucm_lib_dev_MemoryLayout, RetrieveImageList_Success);
#endif

public:
    MemoryLayout() = default;

    // copy semantics
    MemoryLayout(const MemoryLayout&)            = delete;
    MemoryLayout& operator=(const MemoryLayout&) = delete;

    // move semantic
    MemoryLayout(MemoryLayout&&)            = delete;
    MemoryLayout& operator=(MemoryLayout&&) = delete;

    ~MemoryLayout() = default;

    lib::err::Error add_image(const lib::cfg::Image& image) noexcept;
    lib::err::Error add_device(Device::Specs&& specs) noexcept;

    lib::err::Error add_images(const lib::cfg::ImagesList& specs) noexcept;
    lib::err::Error add_devices(fun::vector<Device::Specs>&& specs) noexcept;

    lib::fun::Result<std::shared_ptr<Image>, lib::err::Error>
    image_byname(const fun::string& key) noexcept;
    lib::fun::Result<std::shared_ptr<Device>, lib::err::Error>
    device_byname(const fun::string& key) noexcept;

    lib::fun::Result<std::shared_ptr<Image>, lib::err::Error>
    image_byid(id_type key) noexcept;
    lib::fun::Result<std::shared_ptr<Device>, lib::err::Error>
    device_byid(id_type key) noexcept;

    fun::vector<Image::Specs> image_list(void);

private:
    mutable std::mutex mutex_{};

    fun::map<id_type, std::shared_ptr<Image>> image_byid_{};
    fun::map<id_type, std::shared_ptr<Device>> device_byid_{};

    fun::map<fun::string, std::shared_ptr<Image>> image_byname_{};
    fun::map<fun::string, std::shared_ptr<Device>> device_byname_{};

    lib::fun::Result<std::shared_ptr<Image>, lib::err::Error>
    _image_byid(id_type key) noexcept;
    lib::fun::Result<std::shared_ptr<Image>, lib::err::Error>
    _image_byname(const fun::string& key) noexcept;
    lib::fun::Result<std::shared_ptr<Device>, lib::err::Error>
    _device_byid(id_type key) noexcept;
    lib::fun::Result<std::shared_ptr<Device>, lib::err::Error>
    _device_byname(const fun::string& key) noexcept;

    lib::err::Error _add_memslots(std::shared_ptr<Image>& image,
                                  const lib::cfg::Image& cfg_image) noexcept;
};

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_DEV_MEMORY_LAYOUT_H_
