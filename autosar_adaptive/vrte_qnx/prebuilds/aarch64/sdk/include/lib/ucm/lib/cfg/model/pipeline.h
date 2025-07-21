//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/cfg/model/pipeline.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__PIPELINEFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__PIPELINEFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class pipeline.h pipeline.h ucm/lib/cfg/model/pipeline.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

class Pipeline final
{
public:
    explicit Pipeline(const UCMSFlatBuffer::Pipeline& pipeline) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Pipeline(Pipeline&&)      = default;
    Pipeline(const Pipeline&) = delete;

    Pipeline& operator=(Pipeline&&)      = delete;
    Pipeline& operator=(const Pipeline&) = delete;

    ~Pipeline() = default;

    lib::err::Error parse() const noexcept;

    int generic_timeout() const noexcept;
    int service_timeout() const noexcept;

private:
    const UCMSFlatBuffer::Pipeline& pipeline_;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__PIPELINEFBS_H_
