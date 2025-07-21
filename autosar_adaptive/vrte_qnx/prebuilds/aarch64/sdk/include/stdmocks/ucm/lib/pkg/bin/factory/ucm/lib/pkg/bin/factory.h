//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/pkg/bin/factory.h
/// @brief        Base class for binary SWP process/compose factories.
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_pkg_bin

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__FACTORY_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/utl/file_io.h"
#include "ucm/lib/pkg/bin/handle.h"
#include "ucm/lib/rte/sec/service.h"
#include "ucm/lib/pkg/bin/auth_block.h"
#include "ucm/lib/pkg/bin/swp_process.h"
#include "ucm/lib/upd/swpackage.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace bin {

class Factory : virtual protected ucm::mock::Sequence
{
public:
    explicit Factory(rte::sec::Service& sec_service) : sec_service_{sec_service}
    {}

    Factory(Factory&&)      = default;
    Factory(Factory const&) = delete;

    Factory& operator=(Factory&&)      = default;
    Factory& operator=(Factory const&) = delete;

    virtual ~Factory() = default;

    virtual bool is_supported(uint32_t, uint32_t) const noexcept = 0;

    virtual std::unique_ptr<SWP_Process>
    swp_process(id_type id, const AuthBlock&, const fun::string&,
                lib::pkg::bin::SWP_Process::PackageBlockFiles&& swpfiles) = 0;

protected:
    rte::sec::Service& sec_service_;
};

}  // namespace bin
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__FACTORY_H_
