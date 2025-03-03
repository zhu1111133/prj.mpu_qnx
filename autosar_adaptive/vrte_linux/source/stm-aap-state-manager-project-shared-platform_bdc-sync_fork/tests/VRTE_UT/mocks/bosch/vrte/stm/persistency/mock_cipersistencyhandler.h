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

#ifndef MOCK_CIPERSISTENCYHANDLER_H_INCLUDED
#define MOCK_CIPERSISTENCYHANDLER_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/persistency/ipersistencyhandler.hpp"

#include "mock_base.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace persistency
{

class MockCIPersistencyHandler
{
public:
    MOCK_METHOD2(writeToFile, bool(const std::string&, const std::string&));
    MOCK_CONST_METHOD2(readFromFile, bool(const std::string&, std::string&));
    MOCK_METHOD1(resetValue, bool(const std::string&));
};

MockCIPersistencyHandler* mockCIPersistencyHandlerPtr = nullptr;

class StubCIPersistencyHandler : public CIPersistencyHandler
{
    void initialize() override {}
    bool writeToFile(const std::string& f_key, const std::string& f_value) override
    {
        return mockCIPersistencyHandlerPtr->writeToFile(f_key, f_value);
    }
    bool readFromFile(const std::string& f_key, std::string& f_value) const override
    {
        return mockCIPersistencyHandlerPtr->readFromFile(f_key, f_value);
    }
    bool resetValue(const std::string& f_key) override
    {
        return mockCIPersistencyHandlerPtr->resetValue(f_key);
    }
    void flush() override {}
};

CREATE_MOCK_INSTANCE(MockCIPersistencyHandler, mockCIPersistencyHandlerPtr);

}  // namespace persistency
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_CIPERSISTENCYHANDLER_H_INCLUDED
