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
//
/// @file      Mock_FlatbufferParser.hpp
/// @brief     Mock for the Flatbuffer Parser class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    David Bogdan
//====================================================================================

#ifndef MOCK_FLATBUFFERPARSER_HPP_INCLUDED
#define MOCK_FLATBUFFERPARSER_HPP_INCLUDED

#include "gmock/gmock.h"
#include "cfgldr/IFlatBufferParser.hpp"
#include <stdint.h>

namespace exm
{
namespace testing
{

class Mock_FlatBufferParser : public ::exm::cfgldr::IFlatBufferParser
{
public:
    Mock_FlatBufferParser() {}

    MOCK_METHOD0(isOperational, StdReturnType());
    MOCK_METHOD0(reloadConfiguration, StdReturnType());
    MOCK_METHOD1(getModeGroupARPaths, StdReturnType(::exm::cfgldr::IConfigLoaderDriver::FGsArPathList& container));
    MOCK_METHOD1(getProcessShortNames, StdReturnType(::exm::cfgldr::IConfigLoaderDriver::ShortNames& container));
    MOCK_METHOD1(getProcessNode, const EXMFlatBuffer::Process*(const ::exm::cfgldr::IConfigLoaderDriver::ShortName& processName));
    MOCK_METHOD0(getMachineNode, const EXMFlatBuffer::Machine*());
    MOCK_METHOD1(getModeGroupNode, const EXMFlatBuffer::ModeGroup*(const ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath& groupName));
    MOCK_METHOD0(getEmProcessNode, const EXMFlatBuffer::Process*());
};

} // namespace testing
} // namespace exm

#endif