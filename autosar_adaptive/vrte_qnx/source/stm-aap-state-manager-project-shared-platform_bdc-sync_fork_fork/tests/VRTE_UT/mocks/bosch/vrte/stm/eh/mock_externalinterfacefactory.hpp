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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/eh/mock_externalinterfacefactory.hpp
/// @brief     Mock class for CEventNames
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_EXTERNALINTERFACEFACTORY_HPP_INCLUDED
#define MOCK_EXTERNALINTERFACEFACTORY_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "bosch/vrte/stm/eh/externalinterfacefactory.hpp"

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

#endif  // MOCK_EXTERNALINTERFACEFACTORY_HPP_INCLUDED
