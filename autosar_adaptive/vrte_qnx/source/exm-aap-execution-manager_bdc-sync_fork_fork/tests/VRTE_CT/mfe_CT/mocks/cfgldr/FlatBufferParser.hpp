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
/// @file      FlatBufferParser.hpp
/// @brief     Mock of FlatBufferParser for PRD_MFE_CT.cpp
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Cristian Filip
//====================================================================================

#ifndef FBS_PARSER_HPP_INCLUDED
#define FBS_PARSER_HPP_INCLUDED

#include "gmock/gmock.h"
#include "cfgldr/IFlatBufferParser.hpp"
#include <stdint.h>

namespace exm
{
namespace cfgldr
{

class FlatBufferParser;
extern std::unique_ptr<FlatBufferParser> g_mockFlatBufferParser;

/// @brief Mock of FlatBufferParser for PRD_MFE_CT.cpp
class FlatBufferParser : public IFlatBufferParser
{
public:
    FlatBufferParser() : IFlatBufferParser() {}

    ~FlatBufferParser() {}

    MOCK_METHOD(StdReturnType, isOperationalMock, (), ());
    MOCK_METHOD(StdReturnType, reloadConfigurationMock, (), ());
    MOCK_METHOD(StdReturnType, loadConfigurationMock, (unsigned), ());
    MOCK_METHOD(StdReturnType, getModeGroupARPathsMock, (IConfigLoaderDriver::FGsArPathList&), ());
    MOCK_METHOD(StdReturnType, getProcessShortNamesMock, (IConfigLoaderDriver::ShortNames&), ());
    MOCK_METHOD(const EXMFlatBuffer::Process*, getProcessNodeMock, (const IConfigLoaderDriver::ShortName&), ());
    MOCK_METHOD(const EXMFlatBuffer::Machine*, getMachineNodeMock, (), ());
    MOCK_METHOD(const EXMFlatBuffer::ModeGroup*, getModeGroupNodeMock, (const IConfigLoaderDriver::AutosarArPath&), ());
    MOCK_METHOD(const EXMFlatBuffer::Process*, getEmProcessNodeMock, (), ());

    const EXMFlatBuffer::Machine* getMachineNode()
    {
        return g_mockFlatBufferParser->getMachineNodeMock();
    }

    const EXMFlatBuffer::Process* getProcessNode(const IConfigLoaderDriver::ShortName& processName)
    {
        return g_mockFlatBufferParser->getProcessNodeMock(processName);
    }

    const EXMFlatBuffer::ModeGroup* getModeGroupNode(const IConfigLoaderDriver::AutosarArPath& groupName)
    {
        return g_mockFlatBufferParser->getModeGroupNodeMock(groupName);
    }

    const EXMFlatBuffer::Process* getEmProcessNode()
    {
        return g_mockFlatBufferParser->getEmProcessNodeMock();
    }

    StdReturnType getProcessShortNames(IConfigLoaderDriver::ShortNames& container)
    {
        return g_mockFlatBufferParser->getProcessShortNamesMock(container);
    }

    StdReturnType getModeGroupARPaths(IConfigLoaderDriver::FGsArPathList& container)
    {
        return g_mockFlatBufferParser->getModeGroupARPathsMock(container);
    }

    StdReturnType isOperational()
    {
        return g_mockFlatBufferParser->isOperationalMock();
    }

    StdReturnType reloadConfiguration()
    {
        return g_mockFlatBufferParser->reloadConfigurationMock();
    }

    StdReturnType loadConfiguration(unsigned index)
    {
        return g_mockFlatBufferParser->loadConfigurationMock(index);
    }
};

} // namespace cfgldr
} // namespace exm

#endif