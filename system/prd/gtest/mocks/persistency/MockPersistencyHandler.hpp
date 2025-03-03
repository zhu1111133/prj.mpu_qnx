#ifndef GTEST_MOCKS_PERSISTENCY_MOCK_PERSISTENCY_HANDLER_HPP_
#define GTEST_MOCKS_PERSISTENCY_MOCK_PERSISTENCY_HANDLER_HPP_

#include <gmock/gmock.h>
#include "IPersistencyHandler.hpp"

namespace persistency
{
class MockPersistencyHandler : public IPersistencyHandler
{
public:
    MOCK_METHOD(bool, Initialize, (), (override));
    MOCK_METHOD(bool, WriteToFile, (const std::string& key, const std::string& value), (override));
    MOCK_METHOD(bool, ReadFromFile, (const std::string& key, std::string& value), (const, override));
    MOCK_METHOD(bool, Flush, (), (override));
};
}
#endif

