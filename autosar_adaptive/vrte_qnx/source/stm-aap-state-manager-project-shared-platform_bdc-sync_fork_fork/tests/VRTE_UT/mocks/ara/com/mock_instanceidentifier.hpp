//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/com/mock_instanceidentifier.hpp
/// @brief     Mock implementation of ara::com::InstanceIdentifier
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_INSTANCEIDENTIFIER_HPP_INCLUDED
#define MOCK_INSTANCEIDENTIFIER_HPP_INCLUDED

#include <string>

#include "ara/core/string_view.h"
#include "bosch/vrte/stm/types.hpp"
namespace ara
{
namespace com
{
/// @brief: Stub implementation of ara::com::InstanceIdentifier
class InstanceIdentifier
{
public:
    InstanceIdentifier(){};
    InstanceIdentifier(const ara::core::StringView& str)
        : m_instance(str.data(), str.size())
    {
    }
    inline bool operator==(const InstanceIdentifier& other) const
    {
        return (m_instance == other.m_instance);
    }
    inline bool operator!=(const InstanceIdentifier& other) const
    {
        return (m_instance != other.m_instance);
    }
    inline bool operator<(const InstanceIdentifier& other) const
    {
        return m_instance.compare(other.m_instance) < 0;
    }
    ara::core::StringView ToString() const
    {
        return m_instance.c_str();
    }
    operator bosch::vrte::stm::String() const
    {
        return m_instance;
    }

private:
    bosch::vrte::stm::String m_instance;
};
}  // namespace com

}  // namespace ara

#endif  // MOCK_INSTANCEIDENTIFIER_HPP_INCLUDED
