// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/upd/upload_manager.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__UPLOAD_MANAGER_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__UPLOAD_MANAGER_H_

#include <mutex>
#include "ucm/lib/fun/string.h"

#include "ucm/lib/types.h"
#include "ucm/lib/app/core_context.h"

#include "ucm/lib/upd/phase.h"
#include "ucm/lib/upd/object.h"
#include "ucm/lib/upd/update_context.h"
#include "ucm/lib/upd/upload_writer.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {
#ifndef UCMS_GMOCK_TESTING
class UploadManager final : virtual protected ucm::mock::Sequence
{

public:
    explicit UploadManager(UpdateContext&) {}

    UploadManager(UploadManager&&)      = delete;
    UploadManager(UploadManager const&) = delete;

    UploadManager& operator=(UploadManager&&)      = delete;
    UploadManager& operator=(UploadManager const&) = delete;

    ~UploadManager() = default;

    void enable(bool) noexcept {};
    bool enabled() const noexcept { return pop<bool>(); }

    ara_error_type close() noexcept { return pop<ara_error_type>(); }
    ara_error_type start() noexcept { return pop<ara_error_type>(); }
    ara_error_type start(pkg::bin::SWP_Process::BlockId, std::size_t,
                         std::size_t, std::size_t, std::size_t) noexcept
    {
        return pop<ara_error_type>();
    }

    ara_error_type write(const ara_data_type&, const usize_type&) noexcept
    {
        return pop<ara_error_type>();
    }
    ara_error_type
    write(const uint8_t*, const usize_type&, const usize_type&) noexcept
    {
        return pop<ara_error_type>();
    }

    void write_method(Object::Method) noexcept {};

    UploadWriter::Stage write_stage() const noexcept
    {
        return pop<UploadWriter::Stage>();
    }

    ara_error_type cancel() noexcept { return pop<ara_error_type>(); }
};
#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
class UploadManager_Mock
{
public:
    MOCK_METHOD(bool, enabled, (), (const noexcept));
    MOCK_METHOD(ara_error_type, close, (), (noexcept));
    MOCK_METHOD(ara_error_type, start, (), (noexcept));
    MOCK_METHOD(ara_error_type, write, (), (noexcept));
    MOCK_METHOD(UploadWriter::Stage, write_stage, (), (const, noexcept));
    MOCK_METHOD(ara_error_type, cancel, (), (noexcept));

    UploadManager_Mock()
    {
        using ::testing::Return;
        ON_CALL(*this, enabled).WillByDefault(Return(true));
        ON_CALL(*this, close).WillByDefault(Return(ara_error_type::Ok));
        ON_CALL(*this, start).WillByDefault(Return(ara_error_type::Ok));
        ON_CALL(*this, write).WillByDefault(Return(ara_error_type::Ok));
        ON_CALL(*this, write_stage)
            .WillByDefault(Return(UploadWriter::Stage::kWritingHeader));
        ON_CALL(*this, cancel).WillByDefault(Return(ara_error_type::Ok));
    }
};
#pragma GCC diagnostic pop

using UploadManager_NiceMock = ::testing::NiceMock<UploadManager_Mock>;
using UploadManager_MockPtr  = std::unique_ptr<UploadManager_NiceMock>;
extern UploadManager_MockPtr UploadManager_mock;

class UploadManager final
{
public:
    static UploadManager_MockPtr make_mock()
    {
        return std::make_unique<UploadManager_NiceMock>();
    }

    static UploadManager_Mock& mock() { return *UploadManager_mock; }

public:
    explicit UploadManager(UpdateContext&) {}

    UploadManager(UploadManager&&)      = delete;
    UploadManager(UploadManager const&) = delete;

    UploadManager& operator=(UploadManager&&)      = delete;
    UploadManager& operator=(UploadManager const&) = delete;

    ~UploadManager() = default;

    void enable(bool) noexcept {};
    bool enabled() const noexcept { return mock().enabled(); }

    ara_error_type close() noexcept { return mock().close(); }
    ara_error_type start() noexcept { return mock().start(); }
    ara_error_type start(pkg::bin::SWP_Process::BlockId, std::size_t,
                         std::size_t, std::size_t, std::size_t) noexcept
    {
        return mock().start();
    }

    ara_error_type write(const ara_data_type&, const usize_type&) noexcept
    {
        return mock().write();
    }
    ara_error_type
    write(const uint8_t*, const usize_type&, const usize_type&) noexcept
    {
        return mock().write();
    }

    void write_method(Object::Method) noexcept {};

    UploadWriter::Stage write_stage() const noexcept
    {
        return mock().write_stage();
    }

    ara_error_type cancel() noexcept { return mock().cancel(); }
};

#endif
}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__UPLOAD_MANAGER_H_
