//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/pkg/bin/swp_process.h
/// @brief
/// @copyright    Robert Bosch GmbH  and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__SWP_PROCESS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__SWP_PROCESS_H_

#include <memory>
#include <utility>

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

#include "ucm/lib/utl/file_io.h"
#include "ucm/lib/utl/posix_fd.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/utl/cancel_handler.h"
#include "ucm/lib/pkg/bin/types.h"
#include "ucm/lib/pkg/bin/error.h"
#include "ucm/lib/pkg/bin/auth_block.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/utl/posix_fio.h"

/// @addtogroup bosch_vrte_ucm_lib_pkg_bin
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace bin {

#ifndef UCMS_GMOCK_TESTING
/// @class SWP_Process swp_process.h ucm/lib/pkg/bin/swp_process.h
/// @ingroup bosch_vrte_ucm_lib_pkg_bin
/// @brief Base class for a SWP processor.
///
class SWP_Process : virtual protected ucm::mock::Sequence
{

public:
    enum class BlockId
    {
        kBlockAtag = 0U,
        kBlockBIT,
        kBlockManifest,
        kBlockData,
        kEnumMax
    };
    struct PackageBlockFiles
    {
        fun::string blk_atag_file{};
        fun::string blk_BIT_file{};
        fun::string blk_manifest_file{};
        fun::string blk_data_file{};
    };

    struct RecordInfo
    {
        size_t offset{};
        size_t blocks{};
    };

protected:
    fun::string outdir_{};
    std::array<utl::PosixFIO, static_cast<size_t>(BlockId::kEnumMax)>
        file_descriptors_;
    fun::string mnffile_{};
    fun::vector<fun::string> artefacts_{};
    utl::CancelHandler::CancelPair cancel_info_{false, 0};

    /// @brief Create a SWP processor to extract to directory.
    explicit SWP_Process(const fun::string& outdir,
                         PackageBlockFiles&& swpfiles)
        : file_descriptors_{
              {utl::PosixFIO{std::move(swpfiles.blk_atag_file)},
               utl::PosixFIO{std::move(swpfiles.blk_BIT_file)},
               utl::PosixFIO{std::move(swpfiles.blk_manifest_file)},
               utl::PosixFIO{std::move(swpfiles.blk_data_file)}}}
    {
        (void)outdir;
    }

    SWP_Process(SWP_Process&&)      = delete;
    SWP_Process(SWP_Process const&) = delete;

    SWP_Process& operator=(SWP_Process&&)      = delete;
    SWP_Process& operator=(SWP_Process const&) = delete;

    static lib::err::Error check_outdir(const fun::string&) noexcept
    {
        return pop<lib::err::Error>();
    }

public:
    using ResumeTuple = std::tuple<BlockId, size_t, size_t, size_t, size_t>;

    lib::fun::Result<ResumeTuple, lib::err::Error>
    processed_offset(size_t, bool) noexcept
    {
        bool is_err{ucm::mock::Sequence::pop<bool>()};
        if (is_err) {
            return lib::fun::Result<ResumeTuple, lib::err::Error>{
                ucm::mock::Sequence::pop<lib::err::Error>()};
        }
        return lib::fun::Result<ResumeTuple, lib::err::Error>{
            ucm::mock::Sequence::pop<ResumeTuple>()};
    }

    virtual ~SWP_Process() = default;

    /// @brief Verify the package without extracting it.
    lib::err::Error verify_all() noexcept
    {
        return ucm::mock::Sequence::pop<lib::err::Error>();
    }

    lib::err::Error verify_block(BlockId) noexcept
    {
        return ucm::mock::Sequence::pop<lib::err::Error>();
    }

    /// @brief Extract all of the artefacts from swpfile_ to outdir_.
    lib::err::Error extract_all(bool) noexcept
    {
        return ucm::mock::Sequence::pop<lib::err::Error>();
    }

    lib::err::Error extract_block(BlockId) noexcept
    {
        return ucm::mock::Sequence::pop<lib::err::Error>();
    }

    lib::err::Error verify_block_buff(size_t) noexcept
    {
        return ucm::mock::Sequence::pop<lib::err::Error>();
    }

    lib::fun::Result<const uint8_t*, lib::err::Error>
    extract_block_buff(size_t) noexcept
    {
        bool is_err{ucm::mock::Sequence::pop<bool>()};
        if (is_err) {
            return lib::fun::Result<const uint8_t*, lib::err::Error>{
                ucm::mock::Sequence::pop<lib::err::Error>()};
        }
        return lib::fun::Result<const uint8_t*, lib::err::Error>{
            ucm::mock::Sequence::pop<const uint8_t*>()};
    }

    const fun::string& manifest_file() const noexcept;

    const fun::vector<uint8_t>& manifest_buffer() noexcept;

    const fun::vector<fun::string>& artefacts() const noexcept;

    lib::fun::Result<size_t, lib::err::Error>
    block_fixed_size(BlockId) const noexcept
    {
        bool is_err{ucm::mock::Sequence::pop<bool>()};
        if (is_err) {
            return lib::fun::Result<size_t, lib::err::Error>{
                ucm::mock::Sequence::pop<lib::err::Error>()};
        }
        return lib::fun::Result<size_t, lib::err::Error>{
            ucm::mock::Sequence::pop<size_t>()};
    };

    lib::fun::Result<size_t, lib::err::Error> block_float_size(BlockId) noexcept
    {
        bool is_err{ucm::mock::Sequence::pop<bool>()};
        if (is_err) {
            return lib::fun::Result<size_t, lib::err::Error>{
                ucm::mock::Sequence::pop<lib::err::Error>()};
        }
        return lib::fun::Result<size_t, lib::err::Error>{
            ucm::mock::Sequence::pop<size_t>()};
    };

    lib::fun::Result<size_t, lib::err::Error> block_full_size(BlockId) noexcept
    {
        bool is_err{ucm::mock::Sequence::pop<bool>()};
        if (is_err) {
            return lib::fun::Result<size_t, lib::err::Error>{
                ucm::mock::Sequence::pop<lib::err::Error>()};
        }
        return lib::fun::Result<size_t, lib::err::Error>{
            ucm::mock::Sequence::pop<size_t>()};
    };

    lib::fun::Result<size_t, lib::err::Error>
    buff_block_fixed_size() const noexcept
    {
        bool is_err{ucm::mock::Sequence::pop<bool>()};
        if (is_err) {
            return lib::fun::Result<size_t, lib::err::Error>{
                ucm::mock::Sequence::pop<lib::err::Error>()};
        }
        return lib::fun::Result<size_t, lib::err::Error>{
            ucm::mock::Sequence::pop<size_t>()};
    }

    lib::fun::Result<size_t, lib::err::Error> buff_block_float_size() noexcept
    {
        bool is_err{ucm::mock::Sequence::pop<bool>()};
        if (is_err) {
            return lib::fun::Result<size_t, lib::err::Error>{
                ucm::mock::Sequence::pop<lib::err::Error>()};
        }
        return lib::fun::Result<size_t, lib::err::Error>{
            ucm::mock::Sequence::pop<size_t>()};
    }

    lib::fun::Result<size_t, lib::err::Error> buff_block_full_size() noexcept
    {
        bool is_err{ucm::mock::Sequence::pop<bool>()};
        if (is_err) {
            return lib::fun::Result<size_t, lib::err::Error>{
                ucm::mock::Sequence::pop<lib::err::Error>()};
        }
        return lib::fun::Result<size_t, lib::err::Error>{
            ucm::mock::Sequence::pop<size_t>()};
    }

    virtual size_t record_count() noexcept { return pop<size_t>(); }

    virtual RecordInfo record_info(size_t) noexcept
    {
        return pop<RecordInfo>();
    }

    void buff_block_reset() noexcept {};

    size_t buff_block_write(const uint8_t*, size_t) noexcept
    {
        return pop<size_t>();
    }

    virtual lib::err::Error generate_artefact_list() noexcept = 0;

    lib::err::Error cancel(bool) noexcept { return pop<lib::err::Error>(); };

protected:
    virtual lib::err::Error verify_file() noexcept               = 0;
    virtual lib::err::Error verify_buff(size_t rec_idx) noexcept = 0;
    virtual lib::err::Error verify_block_file(BlockId) noexcept  = 0;

    virtual lib::err::Error process_file(bool ) noexcept = 0;
    virtual lib::fun::Result<const uint8_t*, lib::err::Error>
    process_buff(size_t rec_idx) noexcept                        = 0;
    virtual lib::err::Error process_block_file(BlockId) noexcept = 0;

    virtual lib::fun::Result<ResumeTuple, lib::err::Error>
    blk_processed_offset(size_t, bool) noexcept = 0;

    virtual lib::fun::Result<size_t, lib::err::Error>
        blk_fixed_size(BlockId) const noexcept = 0;
    virtual lib::fun::Result<size_t, lib::err::Error>
        blk_float_size(BlockId) noexcept = 0;
    virtual lib::fun::Result<size_t, lib::err::Error>
        blk_full_size(BlockId) noexcept = 0;

    virtual lib::fun::Result<size_t, lib::err::Error>
    buff_blk_fixed_size() const noexcept = 0;
    virtual lib::fun::Result<size_t, lib::err::Error>
    buff_blk_float_size() noexcept = 0;
    virtual lib::fun::Result<size_t, lib::err::Error>
    buff_blk_full_size() noexcept = 0;

    virtual Block& dblock() noexcept = 0;

    virtual lib::err::Error cancel_processing(bool en) noexcept = 0;

    const char* block_id_str(BlockId) const noexcept
    {
        return ucm::mock::Sequence::pop<const char*>();
    }

    enum class ProcessingState : uint8_t
    {
        kInit,
        kProcessedAtag,
        kProcessedBIT,
        kProcessedManifest,
        kProcessedData,
    };

    ProcessingState process_state_{ProcessingState::kInit};
    ProcessingState verify_state_{ProcessingState::kInit};
};

inline const fun::string& SWP_Process::manifest_file() const noexcept
{
    return mnffile_;
}

inline const fun::vector<fun::string>& SWP_Process::artefacts() const noexcept
{
    return artefacts_;
}

#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
class SWP_Process_Mock
{
public:
    MOCK_METHOD(lib::err::Error, check_outdir, (), (noexcept));
    MOCK_METHOD(lib::err::Error, verify_all, (), (noexcept));
    MOCK_METHOD(lib::err::Error, verify_block, (), (noexcept));
    MOCK_METHOD(lib::err::Error, verify_block_buff, (), (noexcept));
    MOCK_METHOD(lib::err::Error, extract_all, (), (noexcept));
    MOCK_METHOD(lib::err::Error, extract_block, (), (noexcept));
    MOCK_METHOD((lib::fun::Result<const uint8_t*, lib::err::Error>),
                extract_block_buff, (), (noexcept));
    MOCK_METHOD(const fun::string&, manifest_file, (), (const, noexcept));
    MOCK_METHOD(const fun::vector<fun::string>&, artefacts, (),
                (const, noexcept));
    MOCK_METHOD((lib::fun::Result<size_t, lib::err::Error>), block_fixed_size,
                (), (const, noexcept));
    MOCK_METHOD((lib::fun::Result<size_t, lib::err::Error>), block_float_size,
                (), (noexcept));
    MOCK_METHOD((lib::fun::Result<size_t, lib::err::Error>), block_full_size,
                (), (noexcept));
    MOCK_METHOD((lib::fun::Result<size_t, lib::err::Error>),
                buff_block_fixed_size, (), (const, noexcept));
    MOCK_METHOD((lib::fun::Result<size_t, lib::err::Error>),
                buff_block_float_size, (), (noexcept));
    MOCK_METHOD((lib::fun::Result<size_t, lib::err::Error>),
                buff_block_full_size, (), (noexcept));
    MOCK_METHOD(size_t, record_count, (), (noexcept));
    MOCK_METHOD((std::pair<size_t, size_t>), record_info, (), (noexcept));
    MOCK_METHOD(void, buff_block_reset, (), (noexcept));
    MOCK_METHOD(size_t, buff_block_write, (), (noexcept));
    MOCK_METHOD(const char*, block_id_str, (), (const, noexcept));
    MOCK_METHOD(lib::err::Error, cancel, (), (noexcept));

    fun::string dummy_string_{};
    fun::vector<fun::string> dummy_string_vec_{};

    SWP_Process_Mock()
    {
        using ::testing::_;
        using ::testing::Return;
        using ::testing::ReturnRef;
        ON_CALL(*this, check_outdir())
            .WillByDefault(Return(lib::err::no_ara_error()));
        ON_CALL(*this, verify_all())
            .WillByDefault(Return(lib::err::no_ara_error()));
        ON_CALL(*this, verify_block())
            .WillByDefault(Return(lib::err::no_ara_error()));
        ON_CALL(*this, verify_block_buff())
            .WillByDefault(Return(lib::err::no_ara_error()));
        ON_CALL(*this, extract_all())
            .WillByDefault(Return(lib::err::no_ara_error()));
        ON_CALL(*this, extract_block())
            .WillByDefault(Return(lib::err::no_ara_error()));
        ON_CALL(*this, extract_block_buff())
            .WillByDefault(Return(
                lib::fun::Result<const uint8_t*, lib::err::Error>{nullptr}));
        ON_CALL(*this, manifest_file()).WillByDefault(ReturnRef(dummy_string_));
        ON_CALL(*this, artefacts()).WillByDefault(ReturnRef(dummy_string_vec_));
        ON_CALL(*this, block_fixed_size())
            .WillByDefault(
                Return(lib::fun::Result<size_t, lib::err::Error>{0}));
        ON_CALL(*this, block_float_size())
            .WillByDefault(
                Return(lib::fun::Result<size_t, lib::err::Error>{0}));
        ON_CALL(*this, block_full_size())
            .WillByDefault(
                Return(lib::fun::Result<size_t, lib::err::Error>{0}));
        ON_CALL(*this, buff_block_fixed_size())
            .WillByDefault(
                Return(lib::fun::Result<size_t, lib::err::Error>{0}));
        ON_CALL(*this, buff_block_float_size())
            .WillByDefault(
                Return(lib::fun::Result<size_t, lib::err::Error>{0}));
        ON_CALL(*this, buff_block_full_size())
            .WillByDefault(
                Return(lib::fun::Result<size_t, lib::err::Error>{0}));
        ON_CALL(*this, record_count()).WillByDefault(Return(0));
        ON_CALL(*this, record_info())
            .WillByDefault(Return(std::pair<size_t, size_t>{}));
        ON_CALL(*this, buff_block_write()).WillByDefault(Return(0));
        ON_CALL(*this, block_id_str())
            .WillByDefault(Return(dummy_string_.c_str()));
        ON_CALL(*this, cancel())
            .WillByDefault(Return(lib::err::no_ara_error()));
    }
};
#pragma GCC diagnostic pop

using SWP_Process_NiceMock = ::testing::NiceMock<SWP_Process_Mock>;
using SWP_Process_MockPtr  = std::unique_ptr<SWP_Process_NiceMock>;
extern SWP_Process_MockPtr SWP_Process_mock;

class SWP_Process
{

public:
    static SWP_Process_MockPtr make_mock()
    {
        return std::make_unique<SWP_Process_NiceMock>();
    }

    static SWP_Process_Mock& mock() { return *SWP_Process_mock; }

public:
    enum class BlockId
    {
        kBlockAtag = 0U,
        kBlockBIT,
        kBlockManifest,
        kBlockData,
        kEnumMax
    };
    struct PackageBlockFiles
    {
        fun::string blk_atag_file{};
        fun::string blk_BIT_file{};
        fun::string blk_manifest_file{};
        fun::string blk_data_file{};
    };

    struct RecordInfo
    {
        size_t offset{};
        size_t blocks{};
    };

protected:
    explicit SWP_Process(const fun::string& outdir,
                         PackageBlockFiles&& swpfiles)
        : file_descriptors_{
              {utl::PosixFIO{std::move(swpfiles.blk_atag_file)},
               utl::PosixFIO{std::move(swpfiles.blk_BIT_file)},
               utl::PosixFIO{std::move(swpfiles.blk_manifest_file)},
               utl::PosixFIO{std::move(swpfiles.blk_data_file)}}}
    {
        (void)outdir;
    }

    SWP_Process(SWP_Process&&)      = delete;
    SWP_Process(SWP_Process const&) = delete;

    SWP_Process& operator=(SWP_Process&&)      = delete;
    SWP_Process& operator=(SWP_Process const&) = delete;

    static lib::err::Error check_outdir(const fun::string&) noexcept
    {
        return mock().check_outdir();
    };

public:
    virtual ~SWP_Process() = default;

    lib::err::Error verify_all() noexcept { return mock().verify_all(); };
    lib::err::Error verify_block(BlockId) noexcept
    {
        return mock().verify_block();
    };
    lib::err::Error verify_block_buff(size_t) noexcept
    {
        return mock().verify_block_buff();
    };

    lib::err::Error extract_all() noexcept { return mock().extract_all(); };
    lib::err::Error extract_block(BlockId) noexcept
    {
        return mock().extract_block();
    };
    lib::fun::Result<const uint8_t*, lib::err::Error>
    extract_block_buff(size_t) noexcept
    {
        return mock().extract_block_buff();
    };

    const fun::string& manifest_file() const noexcept
    {
        return mock().manifest_file();
    };
    const fun::vector<fun::string>& artefacts() const noexcept
    {
        return mock().artefacts();
    };

    lib::fun::Result<size_t, lib::err::Error>
    block_fixed_size(BlockId) const noexcept
    {
        return mock().block_fixed_size();
    };

    lib::fun::Result<size_t, lib::err::Error> block_float_size(BlockId) noexcept
    {
        return mock().block_float_size();
    };

    lib::fun::Result<size_t, lib::err::Error> block_full_size(BlockId) noexcept
    {
        return mock().block_full_size();
    };

    lib::fun::Result<size_t, lib::err::Error>
    buff_block_fixed_size() const noexcept
    {
        return mock().buff_block_fixed_size();
    };
    lib::fun::Result<size_t, lib::err::Error> buff_block_float_size() noexcept
    {
        return mock().buff_block_float_size();
    };
    lib::fun::Result<size_t, lib::err::Error> buff_block_full_size() noexcept
    {
        return mock().buff_block_full_size();
    };

    virtual size_t record_count() noexcept { return mock().record_count(); };
    virtual RecordInfo record_info(size_t) noexcept
    {
        RecordInfo bf{};
        std::tie(bf.offset, bf.blocks) = mock().record_info();
        return bf;
    };

    void buff_block_reset() noexcept {};
    size_t buff_block_write(const uint8_t*, size_t) noexcept
    {
        return mock().buff_block_write();
    };
    virtual lib::err::Error generate_artefact_list() noexcept = 0;

    lib::err::Error cancel(bool) noexcept { return mock().cancel(); };

protected:
    fun::string outdir_{};
    std::array<utl::PosixFIO, static_cast<size_t>(BlockId::kEnumMax)>
        file_descriptors_;
    fun::string mnffile_{};
    fun::vector<fun::string> artefacts_{};
    utl::CancelHandler::CancelPair cancel_info_{false, 0};

    virtual lib::err::Error verify_file() noexcept                     = 0;
    virtual lib::err::Error verify_buff(size_t rec_idx) noexcept       = 0;
    virtual lib::err::Error verify_block_file(BlockId blk_id) noexcept = 0;

    virtual lib::err::Error process_file() noexcept = 0;
    virtual lib::fun::Result<const uint8_t*, lib::err::Error>
    process_buff(size_t rec_idx) noexcept                               = 0;
    virtual lib::err::Error process_block_file(BlockId blk_id) noexcept = 0;

    virtual lib::fun::Result<size_t, lib::err::Error>
    blk_fixed_size(BlockId blk_id) const noexcept = 0;

    virtual lib::fun::Result<size_t, lib::err::Error>
    blk_float_size(BlockId blk_id) noexcept = 0;

    virtual lib::fun::Result<size_t, lib::err::Error>
    blk_full_size(BlockId blk_id) noexcept = 0;

    virtual lib::err::Error cancel_processing(bool en) noexcept = 0;

    virtual lib::fun::Result<size_t, lib::err::Error>
    buff_blk_fixed_size() const noexcept = 0;
    virtual lib::fun::Result<size_t, lib::err::Error>
    buff_blk_float_size() noexcept = 0;
    virtual lib::fun::Result<size_t, lib::err::Error>
    buff_blk_full_size() noexcept = 0;

    virtual Block& dblock() noexcept = 0;

    enum class ProcessingState : uint8_t
    {
        kInit,
        kProcessedAtag,
        kProcessedBIT,
        kProcessedManifest,
        kProcessedData,
    };

    ProcessingState process_state_{ProcessingState::kInit};
    ProcessingState verify_state_{ProcessingState::kInit};

    const char* block_id_str(BlockId) const noexcept
    {
        return mock().block_id_str();
    };
};

#endif

}  // namespace bin
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__SWP_PROCESS_H_
