//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/model/images/ucm/lib/cfg/model/images.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__IMAGESFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__IMAGESFBS_H_

#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string_view.h"
#include "ucm/lib/cfg/model/memslots_list.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {
#ifndef UCMS_GMOCK_TESTING
class Image final : protected virtual mock::Sequence
{
public:
    explicit Image(const UCMSFlatBuffer::Image&) noexcept {}

    Image(Image&&)      = default;
    Image(const Image&) = delete;

    Image& operator=(Image&&)      = delete;
    Image& operator=(const Image&) = delete;

    ~Image() = default;

    uint32_t id() const noexcept { return pop<uint32_t>(); }

    fun::string_view associated_artefact() const noexcept
    {
        return pop<fun::string_view>();
    };

    uint64_t max_size() const noexcept { return pop<uint64_t>(); };

    const MemSlotsList memslots() const noexcept
    {
        return pop<MemSlotsList>();
    };
};
#else

class Image final
{
public:

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class Image_Mock
    {
    public:
        MOCK_METHOD(uint32_t, id, (), (const, noexcept));
        MOCK_METHOD(fun::string_view, associated_artefact, (),
                    (const, noexcept));
        MOCK_METHOD(uint64_t, max_size, (), (const, noexcept));
        MOCK_METHOD(MemSlotsList, memslots, (), (const, noexcept));

        Image_Mock()
        {
            using ::testing::ByMove;
            using ::testing::Return;
            ON_CALL(*this, id).WillByDefault(Return(0));
            ON_CALL(*this, associated_artefact)
                .WillByDefault(Return(fun::string_view{}));
            ON_CALL(*this, max_size).WillByDefault(Return(0));
            ON_CALL(*this, memslots)
                .WillByDefault(Return(ByMove(MemSlotsList{{}})));
        }
    };
#pragma GCC diagnostic pop

    using Image_NiceMock = ::testing::NiceMock<Image_Mock>;
    using Image_MockPtr  = std::unique_ptr<Image_NiceMock>;
    static Image_MockPtr Image_mock;

    static void make_mock()
    {
        if (not Image_mock) {
            Image_mock = std::make_unique<Image_NiceMock>();
        }
    }

    static Image_Mock& mock() { return *Image_mock; }

    explicit Image(const UCMSFlatBuffer::Image&) noexcept { make_mock(); }

    Image(Image&&)      = default;
    Image(const Image&) = delete;

    Image& operator=(Image&&)      = delete;
    Image& operator=(const Image&) = delete;

    ~Image() = default;

    uint32_t id() const noexcept { return mock().id(); }

    fun::string_view associated_artefact() const noexcept
    {
        return mock().associated_artefact();
    };

    uint64_t max_size() const noexcept { return mock().max_size(); };

    const MemSlotsList memslots() const noexcept { return mock().memslots(); };
};

#endif

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__IMAGESFBS_H_
