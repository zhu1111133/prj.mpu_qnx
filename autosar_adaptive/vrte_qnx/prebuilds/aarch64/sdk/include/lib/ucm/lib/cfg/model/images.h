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

/// @file         ucm/lib/cfg/model/images.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__IMAGESFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__IMAGESFBS_H_

#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string_view.h"
#include "ucm/lib/cfg/model/memslots_list.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class images.h images.h ucm/lib/cfg/model/images.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

class Image final
{
public:
    explicit Image(const UCMSFlatBuffer::Image& img) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Image(Image&&)      = default;
    Image(const Image&) = delete;

    Image& operator=(Image&&)      = delete;
    Image& operator=(const Image&) = delete;

    ~Image() = default;

    uint32_t id() const noexcept;

    fun::string_view associated_artefact() const noexcept;

    uint64_t max_size() const noexcept;

    const MemSlotsList memslots() const noexcept;

private:
    const UCMSFlatBuffer::Image& img_;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__IMAGESFBS_H_
