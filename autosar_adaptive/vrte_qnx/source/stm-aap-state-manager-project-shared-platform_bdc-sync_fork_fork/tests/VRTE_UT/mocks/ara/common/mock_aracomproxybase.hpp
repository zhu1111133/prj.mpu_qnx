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
/// @file      tests/VRTE_UT/mocks/ara/common/mock_aracomproxybase.hpp
/// @brief     Mock implementation of HandleType used by all mocked proxy classes
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef MOCKTYPES_HPMOCK_ARACOMPROXYBASE_HPP_INCLUDEDP_INCLUDED
#define MOCKTYPES_HPMOCK_ARACOMPROXYBASE_HPP_INCLUDEDP_INCLUDED

#include "ara/com/mock_instanceidentifier.hpp"

namespace ara
{

namespace com
{
typedef uint32_t HandleType;
typedef uint32_t FindServiceHandle;
}  // namespace com

namespace common
{
class MockAraComProxyBase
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

    /// @brief : Mocked implementation of FindService Method. Expectations are set on this
    ///          mock method to verify the behaviour of FindService method.
    MOCK_METHOD0(MockFindService, ara::core::Result<std::vector<HandleType>>());
    /// @brief : Mocked implementation of StartFindService Method. Expectations are set on this mock method to verify
    ///          the behaviour of StartFindService method.
    ///          This method only returns a result as set in the test. The parameters from StartFindService are not
    ///          passed here as they are not required for mock implementation.
    MOCK_METHOD0(MockStartFindService, ara::core::Result<ara::com::FindServiceHandle>());
};
}  // namespace common

}  // namespace ara

#endif  // MOCKTYPES_HPMOCK_ARACOMPROXYBASE_HPP_INCLUDEDP_INCLUDED
