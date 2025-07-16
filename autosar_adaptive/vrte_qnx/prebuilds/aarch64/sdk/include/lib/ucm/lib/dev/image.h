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

/// @file         ucm/lib/dev/image.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_LIBRARY_LIB_DEV_IMAGE_H_
#define UCM_LIBRARY_LIB_DEV_IMAGE_H_

#include <sys/types.h>

#include <array>
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/dev/memslot.h"
#include "ucm/lib/utl/object_locker.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {

class Image final : public utl::ObjectLocker
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_dev_Image, CTor);
    FRIEND_TEST(Test_ucm_lib_dev_Image, SetSlots);
    FRIEND_TEST(Test_ucm_lib_dev_Image, PrintSlots);
    FRIEND_TEST(Test_ucm_lib_dev_Image, Slot2Write);
#endif

public:
    using UCMSArtefactTypeEnum = ::UCMSFlatBuffer::ArtefactTypeEnum;

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const id_type num_memslots{2U};

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    const static id_type imgid_invalid;

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const ssize_type maxsize_invalid{ssize_type_max};

    using memslots_array = std::array<std::shared_ptr<MemSlot>, num_memslots>;

    struct Specs
    {
        id_type imgid_{imgid_invalid};
        usize_type maxsize_{static_cast<usize_type>(maxsize_invalid)};
        fun::string associated_artefact_{};
    };

    // copy semantics
    Image(const Image&)            = delete;
    Image& operator=(const Image&) = delete;

    // move semantic
    Image(Image&&) noexcept   = delete;
    Image& operator=(Image&&) = delete;

    ~Image() = default;

    static lib::fun::Result<std::shared_ptr<Image>, lib::err::Error>
    create_shared_ptr(Specs&& specs) noexcept;

    const memslots_array& memslots() const noexcept;
    const Specs& specs() const noexcept;
    const id_type& imgid() const noexcept;
    const usize_type& max_size() const noexcept;
    const fun::string& associated_artefact() const noexcept;

    std::tuple<id_type, std::shared_ptr<MemSlot>>
    slot2write(UCMSArtefactTypeEnum ucms_artefact_type) const noexcept;

    std::tuple<id_type, std::shared_ptr<MemSlot>>
    slot2read(UCMSArtefactTypeEnum ucms_artefact_type) const noexcept;

    void setslots(memslots_array&& slots);

    fun::string printslots() const noexcept;

private:
    Specs specs_;
    memslots_array memslots_{};
    explicit Image(Specs&& specs) noexcept;
    static lib::err::Error check_specs(Specs& specs) noexcept;
};

inline const Image::memslots_array& Image::memslots() const noexcept
{
    return memslots_;
}

inline const Image::Specs& Image::specs() const noexcept
{
    return specs_;
}

inline const id_type& Image::imgid() const noexcept
{
    return specs_.imgid_;
}

inline const fun::string& Image::associated_artefact() const noexcept
{
    return specs_.associated_artefact_;
}

inline const usize_type& Image::max_size() const noexcept
{
    return specs_.maxsize_;
}

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_LIBRARY_LIB_DEV_IMAGE_H_
