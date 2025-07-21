//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/ucm/lib/rte/sec/cert_factory/ucm/lib/rte/sec/cert_factory.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_FACTORY_H_

#include <memory>

#include "ucm/mock/sequence.h"
#include "ucm/lib/rte/sec/cert_ident.h"
#include "ucm/lib/rte/sec/cert_proxy.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {

class CertFactory : virtual protected ucm::mock::Sequence
{
protected:
    explicit CertFactory() = default;

public:
    CertFactory(CertFactory&&)                           = default;
    CertFactory(const CertFactory&)                      = default;

    CertFactory& operator=(CertFactory&&)                = default;
    CertFactory& operator=(const CertFactory&)           = default;

    virtual ~CertFactory()                               = default;

    virtual bool is_supported(const CertIdent&) noexcept = 0;

    virtual std::unique_ptr<CertProxy> create(const CertIdent&) noexcept = 0;

    virtual std::unique_ptr<CertProxy> create(const CertIdent&, const void*,
                                              std::size_t) noexcept      = 0;
};

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__CERT_FACTORY_H_
