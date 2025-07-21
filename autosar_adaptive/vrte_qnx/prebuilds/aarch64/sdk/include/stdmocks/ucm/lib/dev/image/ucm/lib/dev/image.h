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

#include "ucm/lib/dev/memslot.h"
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
class Image final
    : public utl::ObjectLocker
    , virtual protected ucm::mock::Sequence
{

public:
    using UCMSArtefactTypeEnum = ::UCMSFlatBuffer::ArtefactTypeEnum;
    constexpr static const id_type num_memslots{2U};
    constexpr static const id_type imgid_invalid      = id_type_max;
    constexpr static const ssize_type maxsize_invalid = ssize_type_max;

    using memslots_array = std::array<std::shared_ptr<MemSlot>, num_memslots>;

    struct Specs
    {
        id_type imgid_{imgid_invalid};
        usize_type maxsize_{static_cast<usize_type>(maxsize_invalid)};
        fun::string associated_artefact_{};
    };

    explicit Image(Specs&&) noexcept {}

    // copy semantics
    Image(const Image&)            = delete;
    Image& operator=(const Image&) = delete;

    // move semantic
    Image(Image&&) noexcept   = delete;
    Image& operator=(Image&&) = delete;

    ~Image() = default;

    static lib::fun::Result<std::shared_ptr<Image>, lib::err::Error>
    create_shared_ptr(Specs&&) noexcept
    {
        using Result =
            lib::fun::Result<std::shared_ptr<Image>, lib::err::Error>;
        return pop<Result&&>();
    }

    const memslots_array& memslots() const noexcept
    {
        return mock::Sequence::pop<std::array<std::shared_ptr<MemSlot>, 2>&>();
    }
    const Specs& specs() const noexcept
    {
        return mock::Sequence::pop<Specs const&>();
    }
    const id_type& imgid() const noexcept
    {
        return mock::Sequence::pop<id_type const&>();
    }

    const usize_type& max_size() const noexcept
    {
        return pop<const usize_type&>();
    };
    const fun::string& associated_artefact() const noexcept
    {
        return pop<const fun::string&>();
    };

    std::tuple<id_type, std::shared_ptr<MemSlot>>
    slot2write(UCMSArtefactTypeEnum) const noexcept
    {
        return pop<std::tuple<id_type, std::shared_ptr<MemSlot>>>();
    }

    std::tuple<id_type, std::shared_ptr<MemSlot>>
    slot2read(UCMSArtefactTypeEnum) const noexcept
    {
        return pop<std::tuple<id_type, std::shared_ptr<MemSlot>>>();
    }

    void setslots(memslots_array&&) {}

    fun::string printslots() const noexcept
    {
        return mock::Sequence::pop<fun::string>();
    }
};
#else

class Image final
    : public utl::ObjectLocker
    , virtual protected ucm::mock::Sequence
{

public:
    constexpr static const id_type num_memslots{2U};
    constexpr static const id_type imgid_invalid      = id_type_max;
    constexpr static const ssize_type maxsize_invalid = ssize_type_max;

    using memslots_array = std::array<std::shared_ptr<MemSlot>, num_memslots>;

    struct Specs
    {
        id_type imgid_{imgid_invalid};
        usize_type maxsize_{static_cast<usize_type>(maxsize_invalid)};
        fun::string associated_artefact_{};
    };

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
    class Image_Mock
    {
    public:
        using UCMSArtefactTypeEnum = ::UCMSFlatBuffer::ArtefactTypeEnum;
        MOCK_METHOD((lib::fun::Result<std::shared_ptr<Image>, lib::err::Error>),
                    create_shared_ptr, (), (noexcept));
        MOCK_METHOD((const memslots_array&), memslots, (), (const, noexcept));
        MOCK_METHOD((const Specs&), specs, (), (const, noexcept));
        MOCK_METHOD((const id_type&), imgid, (), (const, noexcept));
        MOCK_METHOD((const usize_type&), max_size, (), (const, noexcept));
        MOCK_METHOD((const fun::string&), associated_artefact, (),
                    (const, noexcept));
        MOCK_METHOD((std::tuple<id_type, std::shared_ptr<MemSlot>>), slot2write,
                    (), ());
        MOCK_METHOD((std::tuple<id_type, std::shared_ptr<MemSlot>>), slot2read,
                    (), ());
        MOCK_METHOD((fun::string), printslots, (), (const, noexcept));

        Image_Mock()
        {
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, create_shared_ptr())
                .WillByDefault(Return(
                    lib::fun::Result<std::shared_ptr<Image>, lib::err::Error>{
                        std::shared_ptr<Image>{}}));
            ON_CALL(*this, memslots()).WillByDefault(ReturnRef(ma_));
            ON_CALL(*this, specs()).WillByDefault(ReturnRef(sp_));
            ON_CALL(*this, imgid()).WillByDefault(ReturnRef(sp_.imgid_));
            ON_CALL(*this, max_size()).WillByDefault(ReturnRef(sp_.maxsize_));
            ON_CALL(*this, associated_artefact())
                .WillByDefault(ReturnRef(sp_.associated_artefact_));
            ON_CALL(*this, slot2write())
                .WillByDefault(
                    Return(std::tuple<id_type, std::shared_ptr<MemSlot>>{
                        -1, std::shared_ptr<MemSlot>{}}));
            ON_CALL(*this, slot2read())
                .WillByDefault(
                    Return(std::tuple<id_type, std::shared_ptr<MemSlot>>{
                        -1, std::shared_ptr<MemSlot>{}}));
            ON_CALL(*this, printslots()).WillByDefault(Return(fun::string{}));
        }

    private:
        Specs sp_{};
        memslots_array ma_{};
    };
#pragma GCC diagnostic pop

    using Image_NiceMock = ::testing::NiceMock<Image_Mock>;
    using Image_MockPtr  = std::unique_ptr<Image_NiceMock>;
    static Image_MockPtr Image_mock;
    using UCMSArtefactTypeEnum = ::UCMSFlatBuffer::ArtefactTypeEnum;

    static void make_mock()
    {
        if (not Image_mock) {
            Image_mock = std::make_unique<Image_NiceMock>();
        }
    }

    static Image_Mock& mock() { return *Image_mock; }

    Image() { make_mock(); }

    // copy semantics
    Image(const Image&)            = delete;
    Image& operator=(const Image&) = delete;

    // move semantic
    Image(Image&&) noexcept   = delete;
    Image& operator=(Image&&) = delete;

    ~Image() = default;

    static lib::fun::Result<std::shared_ptr<Image>, lib::err::Error>
    create_shared_ptr(Specs&&) noexcept
    {
        return mock().create_shared_ptr();
    }

    const memslots_array& memslots() const noexcept
    {
        return mock().memslots();
    }
    const Specs& specs() const noexcept { return mock().specs(); }
    const id_type& imgid() const noexcept { return mock().imgid(); }

    const usize_type& max_size() const noexcept { return mock().max_size(); };
    const fun::string& associated_artefact() const noexcept
    {
        return mock().associated_artefact();
    }

    std::tuple<id_type, std::shared_ptr<MemSlot>>
    slot2write(UCMSArtefactTypeEnum)
    {
        return mock().slot2write();
    }

    std::tuple<id_type, std::shared_ptr<MemSlot>>
    slot2read(UCMSArtefactTypeEnum)
    {
        return mock().slot2read();
    }

    fun::string printslots() const noexcept { return mock().printslots(); }

    void setslots(memslots_array&&) {}
};

#pragma GCC diagnostic pop

#endif

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_LIBRARY_LIB_DEV_IMAGE_H_
