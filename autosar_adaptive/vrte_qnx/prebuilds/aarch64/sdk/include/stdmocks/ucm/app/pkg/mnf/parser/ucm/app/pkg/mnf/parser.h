//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/app/pkg/mnf/parser/ucm/app/pkg/mnf/parser.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_mnf

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_MNF_VRTE__PARSER_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_MNF_VRTE__PARSER_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/pkg/mnf/parser.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace mnf {

class Parser : public lib::pkg::mnf::Parser, protected virtual mock::Sequence
{

public:
    explicit Parser() = default;

    Parser(Parser&&)      = default;
    Parser(const Parser&) = default;

    Parser& operator=(Parser&&)      = default;
    Parser& operator=(const Parser&) = default;

    virtual ~Parser() = default;

protected:
    lib::pkg::mnf::Result
    parse_buff_impl(lib::pkg::mnf::ByteVecType&&) noexcept override
    {
        return pop<lib::pkg::mnf::Result&&>();
    }

    lib::pkg::mnf::Result
    parse_file_impl(const ucm::lib::fun::string&) noexcept override
    {
        return pop<lib::pkg::mnf::Result&&>();
    }
};

}  // namespace mnf
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_MNF_VRTE__PARSER_H_
