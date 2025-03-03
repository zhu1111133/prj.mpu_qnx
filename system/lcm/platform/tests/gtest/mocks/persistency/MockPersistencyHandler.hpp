#ifndef TESTS_GTEST_MOCKS_PERSISITENCY_MOCK_PERSISTENCY_HANDLER_HPP
#define TESTS_GTEST_MOCKS_PERSISITENCY_MOCK_PERSISTENCY_HANDLER_HPP

#include <gmock/gmock.h>
#include "persistency/ipersistencyhandler.hpp"

namespace stm
{
namespace persistency
{
class MockPersistencyHandler : public CIPersistencyHandler
{
public:
    MOCK_METHOD(void, Initialize, (), (override));
    MOCK_METHOD(bool, WriteToFile, (const std::string& key, const std::string& value), (override));
    MOCK_METHOD(bool, ReadFromFile, (const std::string& key, std::string& value), (const, override));
    MOCK_METHOD(bool, Flush, (), (override));
    MOCK_METHOD(bool, IsInitializedSuccess, (), (override));
};
}
}
#endif // TESTS_GTEST_MOCKS_PERSISITENCY_MOCK_PERSISTENCY_HANDLER_HPP

