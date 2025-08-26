//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/cfg/model/crypto_certificate_list.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Vishnu Vardhan Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__CRYPTO_CERTIFICATE_LISTFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__CRYPTO_CERTIFICATE_LISTFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fbs/iterable.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/cfg/model/crypto_certificate.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class CryptoCertificateList crypto_certificate_list.h ucm/lib/cfg/model/crypto_certificate_list.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

using CryptoCertificateIterable =
    lib::fbs::Iterable<UCMSFlatBuffer::CryptoCertificate, CryptoCertificate>;

class CryptoCertificateList final : public CryptoCertificateIterable
{
public:
    using CryptoCertificateIterable::CryptoCertificateIterable;

    CryptoCertificateList(CryptoCertificateList&&)      = default;
    CryptoCertificateList(const CryptoCertificateList&) = delete;

    CryptoCertificateList& operator=(CryptoCertificateList&&)      = delete;
    CryptoCertificateList& operator=(const CryptoCertificateList&) = delete;

    ~CryptoCertificateList() override = default;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__CRYPTO_CERTIFICATE_LISTFBS_H_
