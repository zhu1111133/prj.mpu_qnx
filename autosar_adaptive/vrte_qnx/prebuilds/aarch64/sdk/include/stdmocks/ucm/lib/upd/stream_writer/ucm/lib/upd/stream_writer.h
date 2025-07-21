//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/stream_writer/ucm/lib/upd/stream_writer.h
/// @brief        This file contains the declaration of the StreamWriter class.
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__STREAM_WRITER_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__STREAM_WRITER_H_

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
#include "ucm/lib/upd/transaction_stream.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class StreamWriter final : virtual protected ucm::mock::Sequence
{
public:
    enum class Stage : uint8_t
    {
        kWritingHeader,
        kWritingArtefacts
    };

    explicit StreamWriter(UpdateContext&) {}

    StreamWriter(StreamWriter&&)      = delete;
    StreamWriter(StreamWriter const&) = delete;

    StreamWriter& operator=(StreamWriter&&)      = delete;
    StreamWriter& operator=(StreamWriter const&) = delete;

    ~StreamWriter() = default;

    lib::err::Error setup(size_t, bool) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error write(fun::ByteSpan&, size_t) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error finish() { return pop<lib::err::Error>(); }

    err::Error cancel() noexcept { return pop<lib::err::Error>(); };

    static std::unique_ptr<StreamWriter>
    make_stream_writer(UpdateContext&) noexcept
    {
        return pop<std::unique_ptr<StreamWriter>>();
    }
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__STREAM_WRITER_H_
