//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
//=============================================================================

#ifndef MOCK_PERSISTENCYHANDLER_H_INCLUDED
#define MOCK_PERSISTENCYHANDLER_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/persistency/persistencyhandler.hpp"

#include "mock_base.h"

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
    MOCK_METHOD2(writeToFile, bool(const std::string&, const std::string&));
    MOCK_METHOD2(readFromFile, bool(const std::string&, std::string&));
    MOCK_METHOD1(resetValue, bool(const std::string&));
    MOCK_METHOD0(flush, void());
    MOCK_METHOD0(isInitializedSuccess, bool());
};

MockCPersistencyHandler* mockCPersistencyHandlerPtr = nullptr;

bool CPersistencyHandler::writeToFile(const std::string& f_key, const std::string& f_value)
{
    return mockCPersistencyHandlerPtr->writeToFile(f_key, f_value);
}

bool CPersistencyHandler::readFromFile(const std::string& f_key, std::string& f_value) const
{
    return mockCPersistencyHandlerPtr->readFromFile(f_key, f_value);
}

bool CPersistencyHandler::resetValue(const std::string& f_key)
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

CPersistencyHandler::CPersistencyHandler(const std::string& f_storagePortName)
{
    (void)f_storagePortName;
}

CREATE_MOCK_INSTANCE(MockCPersistencyHandler, mockCPersistencyHandlerPtr);

}  // namespace persistency
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_PERSISTENCYHANDLER_H_INCLUDED
