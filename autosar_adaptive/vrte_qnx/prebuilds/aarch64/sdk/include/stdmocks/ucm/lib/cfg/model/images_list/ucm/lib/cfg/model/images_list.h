//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/model/images_list/ucm/lib/cfg/model/images_list.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__IMAGELISTFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__IMAGELISTFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fbs/iterable.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/cfg/model/images.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

using ImageIterable = lib::fbs::Iterable<UCMSFlatBuffer::Image, Image>;

class ImagesList final : public ImageIterable
{
public:
    explicit ImagesList(ImageIterable::VectorPtr v) noexcept : ImageIterable(v)
    {}

    ImagesList(ImagesList&&)      = default;
    ImagesList(const ImagesList&) = delete;

    ImagesList& operator=(ImagesList&&)      = delete;
    ImagesList& operator=(const ImagesList&) = delete;

    ~ImagesList() override = default;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__IMAGELISTFBS_H_
