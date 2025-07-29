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

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/write_verify_hash/ucm/lib/upd/write_verify_hash.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_HASH_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_HASH_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/safe_stdlib.h"
#include "ucm/lib/rte/sec/service.h"
#include "ucm/lib/upd/write_verify_conf.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class WriteVerifyHash : public WriteVerifyConf,
                        virtual protected ucm::mock::Sequence
{
public:
    explicit WriteVerifyHash(rte::sec::Service&) noexcept {}

    WriteVerifyHash(WriteVerifyHash&&)      = delete;
    WriteVerifyHash(const WriteVerifyHash&) = delete;

    WriteVerifyHash& operator=(WriteVerifyHash&&)      = delete;
    WriteVerifyHash& operator=(const WriteVerifyHash&) = delete;

    ~WriteVerifyHash() = default;

    rte::sec::HashProxy* hproxy() noexcept
    {
        return pop<rte::sec::HashProxy*>();
    }

    err::Error hash_proxy_create(const fun::string&) noexcept
    {
        return ucm::mock::Sequence::pop<err::Error>();
    }

    err::Error hash_verify_digest(const fun::string&) noexcept
    {
        return ucm::mock::Sequence::pop<err::Error>();
    }

    err::Error hash_digest_update(utl::PosixFIO&, off_t, off_t) noexcept
    {
        return ucm::mock::Sequence::pop<err::Error>();
    }

    void hash_proxy_reset() noexcept {}
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_HASH_H_
