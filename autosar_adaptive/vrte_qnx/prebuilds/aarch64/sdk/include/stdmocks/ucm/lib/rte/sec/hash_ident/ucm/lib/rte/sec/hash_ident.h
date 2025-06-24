//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/ucm/lib/rte/sec/hash_ident.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sec

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__HASH_IDENT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__HASH_IDENT_H_

#include "ucm/lib/fun/string.h"
#include <ostream>

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sec {

class HashIdent final : virtual protected ucm::mock::Sequence
{

public:
    explicit HashIdent(fun::string&&) {}

    explicit HashIdent(fun::string&&, std::size_t) {}

    explicit HashIdent(fun::string&&, std::size_t, std::size_t) {}

    HashIdent(HashIdent&&)      = default;
    HashIdent(HashIdent const&) = default;

    HashIdent& operator=(HashIdent&&)      = delete;
    HashIdent& operator=(HashIdent const&) = delete;

    ~HashIdent() = default;

    const fun::string& type() const noexcept
    {
        return pop<const fun::string&>();
    }

    std::size_t binsize() const noexcept { return pop<size_t>(); }

    std::size_t txtsize() const noexcept { return pop<size_t>(); }
};

inline bool operator==(const HashIdent& lhs, const HashIdent& rhs)
{
    return lhs.type() == rhs.type();
}

inline bool operator!=(const HashIdent& lhs, const HashIdent& rhs)
{
    return !(lhs == rhs);
}

std::ostream& operator<<(std::ostream& os, const HashIdent& ident) noexcept;

}  // namespace sec
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

namespace std {
template <>
struct hash<bosch::vrte::ucm::lib::rte::sec::HashIdent>
{
    std::size_t operator()(
        const bosch::vrte::ucm::lib::rte::sec::HashIdent& ident) const noexcept
    {
        return std::hash<std::string>{}(ident.type().c_str());
    }
};

template <>
struct equal_to<bosch::vrte::ucm::lib::rte::sec::HashIdent>
{
    bool operator()(const bosch::vrte::ucm::lib::rte::sec::HashIdent& lhs,
                    const bosch::vrte::ucm::lib::rte::sec::HashIdent& rhs) const
    {
        return lhs.type() == rhs.type();
    }
};

template <>
struct less<bosch::vrte::ucm::lib::rte::sec::HashIdent>
{
    bool operator()(const bosch::vrte::ucm::lib::rte::sec::HashIdent& lhs,
                    const bosch::vrte::ucm::lib::rte::sec::HashIdent& rhs) const
    {
        return lhs.type() < rhs.type();
    }
};
}  // namespace std

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SEC__HASH_IDENT_H_
