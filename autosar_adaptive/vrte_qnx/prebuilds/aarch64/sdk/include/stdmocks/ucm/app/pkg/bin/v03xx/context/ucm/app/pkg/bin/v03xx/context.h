//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/app/pkg/bin/v0202/context.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_app_pkg_bin_v0202

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03__CONTEXT_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03__CONTEXT_H_

#include "ucm/lib/buf/array.h"
#include "ucm/app/pkg/bin/context.h"
#include "ucm/app/pkg/bin/v03xx/bitable.h"
#include "ucm/app/pkg/bin/v03xx/auth_block.h"
#include "ucm/app/pkg/bin/v03xx/data_block.h"

/// @addtogroup bosch_vrte_ucm_app_pkg_bin_v03xx
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {
namespace v03xx {

/// @class Context
/// @ingroup bosch_vrte_ucm_app_pkg_bin_v03xx
/// @brief Context implementation.

class Context : public bosch::vrte::ucm::app::pkg::bin::Context
{
    constexpr static size_t data_buff_size = v03xx::DataBlock::total_size();
    constexpr static size_t auth_buff_size = v03xx::AuthBlock::total_size();

    using Base     = bosch::vrte::ucm::app::pkg::bin::Context;
    using AuthBuff = bosch::vrte::ucm::lib::buf::Array<auth_buff_size>;
    using DataBuff = bosch::vrte::ucm::lib::buf::Array<data_buff_size>;

public:
    explicit Context(lib::rte::sec::Service& sec_service)
        : bosch::vrte::ucm::app::pkg::bin::Context(sec_service)
    {}

    Context(Context&&)      = delete;
    Context(Context const&) = delete;

    Context& operator=(Context&&)      = delete;
    Context& operator=(Context const&) = delete;

    virtual ~Context() = default;

    Buffer& data_buffer() noexcept override { return pop<Buffer&>(); }
    Buffer& auth_buffer() noexcept override { return pop<Buffer&>(); }
};

}  // namespace v03xx
}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN_V03XX__CONTEXT_H_
