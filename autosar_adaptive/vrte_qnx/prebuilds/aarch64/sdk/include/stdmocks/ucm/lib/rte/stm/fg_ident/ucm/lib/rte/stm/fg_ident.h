//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/stm/fg_ident.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_IDENT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_IDENT_H_

#include "ucm/lib/fun/string.h"

/// @defgroup bosch_vrte_ucm_lib_rte_stm__FG_Ident__ut Function group identity
/// @ingroup bosch_vrte_ucm_lib_rte_stm__ut
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace stm {

/// @brief Identity of a function group.
///
/// The class represents a unique identification of a function group (FG).
/// At the moment a unique string is designated to serve as unique identifier
/// for function group. In future this could change and the new type should be
/// transformed to a fun::string name by the constructor.
class FG_Ident final
{
public:
    /// @brief Construct the FG Identity object.
    FG_Ident(fun::string&& value) : name_(std::move(value)) {}

    /// @brief Construct the FG Identity object.
    FG_Ident(const fun::string& value) : name_{value} {}

    FG_Ident(FG_Ident&&)      = default;
    FG_Ident(FG_Ident const&) = default;

    FG_Ident& operator=(FG_Ident&&)      = default;
    FG_Ident& operator=(FG_Ident const&) = default;

    ~FG_Ident() = default;

    /// @brief Read accessor for the identity name.
    const fun::string& name() const noexcept;

private:
    const fun::string name_;
};

inline const fun::string& FG_Ident::name() const noexcept
{
    return name_;
}

inline bool operator==(const FG_Ident& lhs, const FG_Ident& rhs)
{
    return lhs.name() == rhs.name();
}

inline bool operator!=(const FG_Ident& lhs, const FG_Ident& rhs)
{
    return !(lhs == rhs);
}

inline std::ostream& operator<<(std::ostream& os, const FG_Ident&) noexcept
{
    return os;
}

}  // namespace stm
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

namespace std {
template <>
struct hash<bosch::vrte::ucm::lib::rte::stm::FG_Ident>
{
    std::size_t operator()(
        const bosch::vrte::ucm::lib::rte::stm::FG_Ident& ident) const noexcept
    {
        return std::hash<std::string>{}(ident.name().c_str());
    }
};

template <>
struct equal_to<bosch::vrte::ucm::lib::rte::stm::FG_Ident>
{
    bool operator()(const bosch::vrte::ucm::lib::rte::stm::FG_Ident& lhs,
                    const bosch::vrte::ucm::lib::rte::stm::FG_Ident& rhs) const
    {
        return lhs.name() == rhs.name();
    }
};

template <>
struct less<bosch::vrte::ucm::lib::rte::stm::FG_Ident>
{
    bool operator()(const bosch::vrte::ucm::lib::rte::stm::FG_Ident& lhs,
                    const bosch::vrte::ucm::lib::rte::stm::FG_Ident& rhs) const
    {
        return lhs.name() < rhs.name();
    }
};
}  // namespace std

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_STM__FG_IDENT_H_
