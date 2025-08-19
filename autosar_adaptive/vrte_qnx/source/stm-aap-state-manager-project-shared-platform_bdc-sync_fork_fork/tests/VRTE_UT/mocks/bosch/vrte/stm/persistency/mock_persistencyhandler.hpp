//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/persistency/mock_persistencyhandler.hpp
/// @brief     Mock of CPersistencyHandler.
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_PERSISTENCYHANDLER_HPP_INCLUDED
#define MOCK_PERSISTENCYHANDLER_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "bosch/vrte/stm/persistency/persistencyhandler.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace persistency
{

/// @brief: Mock implementation of persistency::CPersistencyHandler
class MockCPersistencyHandler
{
public:
    MOCK_METHOD2(writeToFile, bool(const bosch::vrte::stm::String&, const bosch::vrte::stm::String&));
    MOCK_METHOD2(readFromFile, bool(const bosch::vrte::stm::String&, bosch::vrte::stm::String&));
    MOCK_METHOD1(resetValue, bool(const bosch::vrte::stm::String&));
    MOCK_METHOD0(flush, void());
    MOCK_METHOD0(isInitializedSuccess, bool());
};

MockCPersistencyHandler* mockCPersistencyHandlerPtr = nullptr;

bool CPersistencyHandler::writeToFile(const bosch::vrte::stm::String& f_key, const bosch::vrte::stm::String& f_value)
{
    return mockCPersistencyHandlerPtr->writeToFile(f_key, f_value);
}

bool CPersistencyHandler::readFromFile(const bosch::vrte::stm::String& f_key, bosch::vrte::stm::String& f_value) const
{
    return mockCPersistencyHandlerPtr->readFromFile(f_key, f_value);
}

bool CPersistencyHandler::resetValue(const bosch::vrte::stm::String& f_key)
{
    return mockCPersistencyHandlerPtr->resetValue(f_key);
};

void CPersistencyHandler::flush()
{
    return mockCPersistencyHandlerPtr->flush();
}

bool CPersistencyHandler::isInitializedSuccess()
{
    return mockCPersistencyHandlerPtr->isInitializedSuccess();
}

void CPersistencyHandler::initialize() {}

CPersistencyHandler::CPersistencyHandler(const bosch::vrte::stm::String& f_storagePortName)
{
    (void)f_storagePortName;
}

CREATE_MOCK_INSTANCE(MockCPersistencyHandler, mockCPersistencyHandlerPtr);

}  // namespace persistency
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

namespace ara {
    namespace per {
        // Mock implementation of RemoveKeyValueStorageCache function
        ara::core::Result<void> RemoveKeyValueStorageCache(std::shared_ptr<void> /*kvsImpl*/) noexcept
        {
            ara::core::Result<void> result = ara::core::Result<void>::FromValue();
            return result;
        }
    }
}

#endif  // MOCK_PERSISTENCYHANDLER_HPP_INCLUDED
