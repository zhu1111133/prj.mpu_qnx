//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      Mock_ISerialize.hpp
/// @brief     Mock for the ISerialize.hpp class
/// @author    baetz
//====================================================================================

#ifndef QNX_EXM_TEST_COMPONENT_UTILS_MOCKS_MOCK_ISERIALIZE_HPP_
#define QNX_EXM_TEST_COMPONENT_UTILS_MOCKS_MOCK_ISERIALIZE_HPP_

#include "gmock/gmock.h"
#include "utils/ISerialize.hpp"

namespace exm
{

namespace testing
{

class Mock_ISerialize : public utils::ISerialize
{
public:
    MOCK_CONST_METHOD3(Serialize, StdReturnType(uint8_t* const buffer, uint32_t* offset, uint32_t maxSize));
    MOCK_METHOD3(DeSerialize, StdReturnType(const uint8_t* const buffer, uint32_t* offset, uint32_t maxSize));
    MOCK_CONST_METHOD0(GetSerializedSize, uint32_t());
};

} // namespace testing

} // namespace exm

#endif // QNX_EXM_TEST_COMPONENT_UTILS_MOCKS_MOCK_ISERIALIZE_HPP_
