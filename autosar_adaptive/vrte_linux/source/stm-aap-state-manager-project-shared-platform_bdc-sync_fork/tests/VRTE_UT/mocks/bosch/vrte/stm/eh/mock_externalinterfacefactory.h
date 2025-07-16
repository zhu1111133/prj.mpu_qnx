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

#ifndef MOCK_EXTERNALINTERFACEFACTORY_H_INCLUDED
#define MOCK_EXTERNALINTERFACEFACTORY_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/eh/externalinterfacefactory.hpp"

#include "mock_base.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// @brief: Mock implementation of eh::CExternalInterfacesFactory
class MockCExternalInterfacesFactory
{
public:
    MOCK_METHOD0(start, void());
};

MockCExternalInterfacesFactory* mockCExternalInterfacesFactoryPtr = nullptr;

void CExternalInterfacesFactory::start()
{
    mockCExternalInterfacesFactoryPtr->start();
}

void CExternalInterfacesFactory::create() {}

CExternalInterfacesFactory::CExternalInterfacesFactory(CIEventHandler& eh)
    : m_eh(eh)
{
}

CExternalInterfacesFactory::~CExternalInterfacesFactory() = default;

CREATE_MOCK_INSTANCE(MockCExternalInterfacesFactory, mockCExternalInterfacesFactoryPtr);

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_EXTERNALINTERFACEFACTORY_H_INCLUDED
