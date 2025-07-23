//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp
/// @brief     Mock for class "CIPersistencyHandler"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_IPERSISTENCYHANDLER_HPP_INCLUDED
#define MOCK_IPERSISTENCYHANDLER_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/persistency/ipersistencyhandler.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace persistency
{
class Mock_CIPersistencyHandler
{
public:
    MOCK_METHOD0(initialize, void());
    MOCK_METHOD2(writeToFile, bool(const bosch::vrte::stm::String&, const bosch::vrte::stm::String&));
    MOCK_CONST_METHOD2(readFromFile, bool(const bosch::vrte::stm::String&, bosch::vrte::stm::String&));
    MOCK_METHOD1(resetValue, bool(const bosch::vrte::stm::String&));
    MOCK_METHOD0(flush, void());
    MOCK_METHOD0(isInitializedSuccess, bool());
};

Mock_CIPersistencyHandler* g_mockCIPersistencyHandler = nullptr;
CREATE_MOCK_INSTANCE(Mock_CIPersistencyHandler, g_mockCIPersistencyHandler);

class CIPersistencyHandlerMockDelegate : public CIPersistencyHandler
{
public:
    void initialize()
    {
        g_mockCIPersistencyHandler->initialize();
    }

    bool writeToFile(const bosch::vrte::stm::String& f_key, const bosch::vrte::stm::String& f_value)
    {
        return g_mockCIPersistencyHandler->writeToFile(f_key, f_value);
    }

    bool readFromFile(const bosch::vrte::stm::String& f_key, bosch::vrte::stm::String& f_value) const
    {
        return g_mockCIPersistencyHandler->readFromFile(f_key, f_value);
    }

    bool resetValue(const bosch::vrte::stm::String& f_key)
    {
        return g_mockCIPersistencyHandler->resetValue(f_key);
    }

    void flush()
    {
        g_mockCIPersistencyHandler->flush();
    }

    bool isInitializedSuccess()
    {
        return g_mockCIPersistencyHandler->isInitializedSuccess();
    }
};

}  // namespace persistency
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // MOCK_IPERSISTENCYHANDLER_HPP_INCLUDED
