//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/cfg/model/crypto_provider_list.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__CRYPTO_PROVIDER_LISTFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__CRYPTO_PROVIDER_LISTFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fbs/iterable.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/cfg/model/crypto_provider.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class CryptoProviderList crypto_provider.h ucm/lib/cfg/model/crypto_provider.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

using CryptoProviderIterable =
    lib::fbs::Iterable<UCMSFlatBuffer::CryptoProvider, CryptoProvider>;

class CryptoProviderList final : public CryptoProviderIterable
{
public:
    using CryptoProviderIterable::CryptoProviderIterable;

    CryptoProviderList(CryptoProviderList&&)      = default;
    CryptoProviderList(const CryptoProviderList&) = delete;

    CryptoProviderList& operator=(CryptoProviderList&&)      = delete;
    CryptoProviderList& operator=(const CryptoProviderList&) = delete;

    ~CryptoProviderList() override = default;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__CRYPTO_CERTIFICATE_LISTFBS_H_
