//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/cfg/model/security_settings.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Vishnu Vardhan Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__SECSETFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__SECSETFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/cfg/model/general.h"
#include "ucm/lib/cfg/model/pipeline.h"
#include "ucm/lib/cfg/model/devices.h"
#include "ucm/lib/cfg/model/devices_list.h"
#include "ucm/lib/cfg/model/images.h"
#include "ucm/lib/cfg/model/crypto_certificate_list.h"
#include "ucm/lib/cfg/model/crypto_provider_list.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class SecuritySettings security_settings.h ucm/lib/cfg/model/security_settings.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

class SecuritySettings final
{
    using FBuffType = ucm::lib::cfg::fbs::Flatcfg;

public:
    explicit SecuritySettings(const FBuffType& fb_ucm) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    SecuritySettings(SecuritySettings&&)      = default;
    SecuritySettings(const SecuritySettings&) = delete;

    SecuritySettings& operator=(SecuritySettings&&)      = delete;
    SecuritySettings& operator=(const SecuritySettings&) = delete;

    ~SecuritySettings() = default;

    /// @brief validates the Root Certificate name and size of Crypto Provider list
    ///
    /// This method performs checks to ensure the following:
    /// - First Certificate is "RootCertificate"
    /// - Check atleast 1 crypto provider is present
    ///
    /// @return Error object containing information about the success or failure of parsing:
    ///         - lib::err::ARACode::OperationNotPermitted if above mentioned checks fail
    ///         - lib::err::ARACode::Ok if above mentioned checks pass
    lib::err::Error parse() const noexcept;

    /// @brief Retrieves the list of Crypto Certificates
    /// @return CryptoCertificateList
    CryptoCertificateList crypto_certificates() const noexcept;

    /// @brief Retrieves the list of Crypto Providers
    /// @return CryptoProviderList
    CryptoProviderList crypto_providers() const noexcept;

private:
    const FBuffType& fb_ucm_;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__SECSETFBS_H_
