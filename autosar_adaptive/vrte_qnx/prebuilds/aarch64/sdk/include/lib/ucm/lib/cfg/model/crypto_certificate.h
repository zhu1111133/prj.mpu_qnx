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

/// @file         ucm/lib/cfg/model/crypto_certificate.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Vishnu Vardhan Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__CRYPTOCERTFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__CRYPTOCERTFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/fun/string_view.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class crypto_certificate.h crypto_certificate.h ucm/lib/cfg/model/crypto_certificate.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

class CryptoCertificate final
{
public:

    /// @brief Constructs a CryptoCertificate object using the provided UCMSFlatBuffer::CryptoCertificate object.
    /// @return None
    explicit CryptoCertificate(
        const UCMSFlatBuffer::CryptoCertificate& CryptoCertificate) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    CryptoCertificate(CryptoCertificate&&)      = default;
    CryptoCertificate(const CryptoCertificate&) = delete;

    CryptoCertificate& operator=(CryptoCertificate&&)      = delete;
    CryptoCertificate& operator=(const CryptoCertificate&) = delete;

    ~CryptoCertificate() = default;

    lib::err::Error parse() const noexcept;

    /// @brief Returns the name of the CryptoCertificate.
    /// @return A string_view containing the name of the CryptoCertificate.
    lib::fun::string_view name() const noexcept;

    /// @brief Returns the instance specifier of the CryptoCertificate.
    /// @return A string_view containing the instance specifier of the CryptoCertificate.
    lib::fun::string_view instance_specifier() const noexcept;

private:
    const UCMSFlatBuffer::CryptoCertificate& crypto_certificate_;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__CRYPTOCERTFBS_H_
