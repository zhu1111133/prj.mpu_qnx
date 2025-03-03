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
/// @file      tests/VRTE_UT/mocks/ara/common/mock_aracomproxybase.h
/// @brief     Mock implementation of HandleType used by all mocked proxy classes
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef MOCK_ARACOMPROXYBASE_H_INCLUDED
#define MOCK_ARACOMPROXYBASE_H_INCLUDED

#include "ara/com/mock_instanceidentifier.h"
#include "ara/com/types.h"

#include "gmock/gmock.h"

namespace ara
{
namespace common
{
class AraComProxyBase
{
public:
    /// @brief : Stub implementation of the HandleType class.
    class HandleType
    {
    public:
        HandleType(const ara::com::InstanceIdentifier& f_instance)
            : m_instance(f_instance)
        {
        }

        inline bool operator==(const HandleType& other) const
        {
            return (m_instance == other.GetInstanceId());
        }

        const ara::com::InstanceIdentifier& GetInstanceId() const
        {
            return m_instance;
        }

    private:
        ara::com::InstanceIdentifier m_instance;
    };

    MOCK_METHOD0(FindServiceImpl, ara::core::Result<std::vector<HandleType>>());
    MOCK_METHOD0(StartFindServiceImpl, ara::core::Result<ara::com::FindServiceHandle>());
};
}  // namespace common

}  // namespace ara

#endif  // MOCK_ARACOMPROXYBASE_H_INCLUDED
