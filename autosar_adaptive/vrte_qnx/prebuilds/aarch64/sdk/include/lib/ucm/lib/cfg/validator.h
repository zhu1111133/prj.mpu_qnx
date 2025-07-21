//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/cfg/validator.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_CFG_VALIDATOR_H_
#define UCM_AAP_LIBRARY_LIB_CFG_VALIDATOR_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/cfg/model/model.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

class Validator
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_cfg__Validator, TEST__Ctor);
#endif

public:
    virtual ~Validator() = default;

    virtual lib::err::Error
    operator()(const lib::cfg::Model& model) noexcept = 0;

    Validator() = default;

    Validator(Validator&&) noexcept   = delete;
    Validator& operator=(Validator&&) = delete;

    Validator(const Validator&)            = delete;
    Validator& operator=(const Validator&) = delete;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_CFG_VALIDATOR_H_
