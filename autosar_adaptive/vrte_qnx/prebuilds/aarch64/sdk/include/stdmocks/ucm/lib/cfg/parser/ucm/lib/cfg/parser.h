//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/parser/ucm/lib/cfg/parser.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_CFG_PARSER_H_
#define UCM_AAP_LIBRARY_LIB_CFG_PARSER_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/cfg/table.h"
#include "ucm/lib/cfg/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

class Parser : virtual protected ucm::mock::Sequence
{
public:
    virtual ~Parser() = default;

    virtual Result parse_file() noexcept = 0;

protected:
    Parser() = default;

    Parser(Parser&&) noexcept   = default;
    Parser& operator=(Parser&&) = default;

    Parser(const Parser&)            = default;
    Parser& operator=(const Parser&) = default;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_CFG_PARSER_H_
