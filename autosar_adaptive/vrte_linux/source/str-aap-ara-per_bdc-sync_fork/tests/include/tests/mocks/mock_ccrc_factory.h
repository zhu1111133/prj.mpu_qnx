/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CCRC_FACTORY_H
#define MOCK_CCRC_FACTORY_H

#include "utils/ccrc_factory.h"

#include <gmock/gmock.h>

using ara::core::Result;

using utils::CICrc;
using utils::CrcAlgo;

class MockCCrcFactory
{
public:
    MOCK_METHOD(Result<std::shared_ptr<CICrc>>, create, (std::size_t, CrcAlgo));
};

MockCCrcFactory* mockCCrcFactoryPtr = nullptr;

namespace utils
{

CCrcFactory::~CCrcFactory()
{ }

Result<std::shared_ptr<CICrc>>
CCrcFactory::create(std::size_t length, CrcAlgo algorithm)
{
    return mockCCrcFactoryPtr->create(length, algorithm);
}

}  // namespace utils

#endif  // MOCK_CCRC_FACTORY_H
