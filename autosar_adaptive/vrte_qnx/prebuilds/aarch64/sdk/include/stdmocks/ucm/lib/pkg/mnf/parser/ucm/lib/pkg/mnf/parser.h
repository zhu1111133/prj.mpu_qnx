//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/pkg/mnf/parser/ucm/lib/pkg/mnf/parser.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__PARSER_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__PARSER_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/pkg/mnf/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

class Parser : protected virtual mock::Sequence
{
public:
    virtual ~Parser() = default;

    Result parse_file(const fun::string& str) noexcept
    {
        return parse_file_impl(str);
    }

    Result parse_buff(ByteVecType&& buff) noexcept
    {
        return parse_buff_impl(std::move(buff));
    }

    Result parse_buff(const void* buff, size_t size) noexcept
    {
        if ((buff != nullptr) and (size > 0U)) {
            ByteVecType vec{static_cast<const uint8_t*>(buff),
                            static_cast<const uint8_t*>(buff) + size};
            return parse_buff(std::move(vec));
        }
        Error err{lib::err::ARACode::InvalidPackageManifest};
        return Result{std::move(err)};
    }

protected:
    explicit Parser() = default;

    Parser(Parser&&)      = default;
    Parser(const Parser&) = default;

    Parser& operator=(Parser&&)      = default;
    Parser& operator=(const Parser&) = default;

    virtual Result parse_buff_impl(ByteVecType&& buff) noexcept = 0;

    virtual Result parse_file_impl(const fun::string& file) noexcept = 0;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__PARSER_H_
