//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/upload_writer/ucm/lib/upd/upload_writer.h
/// @brief        This file contains the declaration of the UploadWriter class.
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__UPLOAD_WRITER_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__UPLOAD_WRITER_H_

#include <cstdint>

#include "ucm/mock/sequence.h"

#include "ucm/lib/app/core_context.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fsm/types.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/fun/span.h"
#include "ucm/lib/pkg/bin/auth_block.h"
#include "ucm/lib/types.h"
#include "ucm/lib/upd/object.h"
#include "ucm/lib/upd/phase.h"
#include "ucm/lib/upd/swpackage.h"
#include "ucm/lib/upd/update_context.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class UploadWriter final : virtual protected ucm::mock::Sequence
{
public:
    enum class Stage : uint8_t
    {
        kWritingHeader,
        kWritingArtefacts
    };

    struct SizeCounters
    {
        size_t block_sz{};
        size_t block_rx_sz{};
        size_t head_blocks_sz{};
        size_t tot_rx_sz{};
        off_t file_offset{};
    };

    explicit UploadWriter(UpdateContext&) {}

    UploadWriter(UploadWriter&&)      = delete;
    UploadWriter(UploadWriter const&) = delete;

    UploadWriter& operator=(UploadWriter&&)      = delete;
    UploadWriter& operator=(UploadWriter const&) = delete;

    ~UploadWriter() = default;

    void state(fsm::TransferStateName) noexcept {}

    lib::err::Error start() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error start(pkg::bin::SWP_Process::BlockId, std::size_t,
                          std::size_t, std::size_t, std::size_t) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error write(const uint8_t*, size_t)
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error finish() noexcept { return pop<lib::err::Error>(); }

    Stage stage() const noexcept { return pop<Stage>(); };

    lib::err::Error cancel() noexcept { return pop<lib::err::Error>(); }
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__UPLOAD_WRITER_H_
