//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/write_verify/ucm/lib/upd/write_verify.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/utl/fs/path.h"
#include "ucm/lib/swc/fs/file_tree.h"
#include "ucm/lib/rte/sec/service.h"
#include "ucm/lib/upd/info_artefact.h"
#include "ucm/lib/upd/write_verify_hash.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class WriteVerify : virtual protected ucm::mock::Sequence,
                    public WriteVerifyHash
{
public:
    using CancelCallback = std::function<bool()>;

    static err::Error
    verify(const swc::fs::PathList&, const fun::vector<swc::fs::FileTree>&,
           CancelCallback&&, const char* art_root_path = nullptr) noexcept
    {
        (void)art_root_path;
        return pop<err::Error>();
    }

    static err::Error
    verify(const swc::fs::PathList&, const fun::vector<swc::fs::FileTree>&,
           const char* art_root_path = nullptr) noexcept
    {
        (void)art_root_path;
        return pop<err::Error>();
    }

    explicit WriteVerify(rte::sec::Service& sservice) noexcept
        : WriteVerifyHash{sservice}
    {}

    WriteVerify(WriteVerify&&)      = delete;
    WriteVerify(const WriteVerify&) = delete;

    WriteVerify& operator=(WriteVerify&&)      = delete;
    WriteVerify& operator=(const WriteVerify&) = delete;

    virtual ~WriteVerify() = default;

    virtual err::Error verify() noexcept { return pop<err::Error>(); }

    virtual err::Error verify(const InfoArtefact::Line&) noexcept
    {
        return pop<err::Error>();
    }

    virtual err::Error
    verify(utl::PosixFIO&, const InfoArtefact::Line&) noexcept
    {
        return pop<err::Error>();
    }

protected:
    InfoArtefact::Line* info_line() noexcept
    {
        return pop<InfoArtefact::Line*>();
    }

    InfoArtefact* info_artefact() noexcept { return pop<InfoArtefact*>(); }
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_H_
