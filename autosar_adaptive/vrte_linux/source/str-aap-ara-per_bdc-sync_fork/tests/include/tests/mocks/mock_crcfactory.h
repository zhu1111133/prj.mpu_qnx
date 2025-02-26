/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CRCFACTORY_H
#define MOCK_CRCFACTORY_H

#include "utils/icrc_factory.h"

#include <gmock/gmock.h>

using ara::core::Result;

using utils::CICrc;
using utils::CrcAlgo;
using utils::ICrcFactory;

class MockCrcFactory : public ICrcFactory
{
public:
    MOCK_METHOD(Result<std::shared_ptr<CICrc>>, create, (std::size_t, CrcAlgo), (override));
};

#endif  // MOCK_CRCFACTORY_H
