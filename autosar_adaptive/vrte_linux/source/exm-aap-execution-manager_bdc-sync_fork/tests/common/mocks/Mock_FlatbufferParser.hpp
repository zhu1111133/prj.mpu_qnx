//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      Mock_FlatbufferParser.hpp
/// @brief     Mock for the Flatbuffer Parser class
/// @copyright DENSO Corporation 2022
/// @author    David Bogdan
//=============================================================================

#ifndef MOCK_FLATBUFFERPARSER_HPP_INCLUDED
#define MOCK_FLATBUFFERPARSER_HPP_INCLUDED

#include "gmock/gmock.h"
#include "cfgldr/FlatBufferParser.hpp"
#include <stdint.h>

namespace exm
{
namespace testing
{

class Mock_FlatBufferParser : public ::exm::cfgldr::FlatBufferParser {
    public:
        Mock_FlatBufferParser() {
           
        }

        MOCK_METHOD0(isOperational,
            bool());
        MOCK_METHOD0(reloadConfiguration,
            StdReturnType());
        MOCK_METHOD1(getModeGroupShortNames,
            StdReturnType(::exm::cfgldr::IConfigLoaderDriver::ShortNames& container));
        MOCK_METHOD1(getProcessShortNames,
            StdReturnType(::exm::cfgldr::IConfigLoaderDriver::ShortNames& container));
        MOCK_METHOD1(getProcessNode,
            const EXMFlatBuffer::Process*(::exm::cfgldr::IConfigLoaderDriver::ShortName processName));
        MOCK_METHOD0(getMachineNode,
            const EXMFlatBuffer::Process*());
        MOCK_METHOD1(getModeGroupNode,
            const EXMFlatBuffer::Process*(::exm::cfgldr::IConfigLoaderDriver::ShortName groupName));

        StdReturnType reloadConfiguration_real() {
            return flatbufferparser.reloadConfiguration();
        }

        StdReturnType isOperational_real() {
            return flatbufferparser.isOperational();
        }

        const EXMFlatBuffer::Process* getProcessNode_real(::exm::cfgldr::IConfigLoaderDriver::ShortName processName) {
            return flatbufferparser.getProcessNode(processName);
        }

        const EXMFlatBuffer::Machine* getMachineNode_real() {
            return flatbufferparser.getMachineNode();
        }

        const EXMFlatBuffer::ModeGroup* getModeGroupNode_real(::exm::cfgldr::IConfigLoaderDriver::ShortName groupName) {
            return flatbufferparser.getModeGroupNode(groupName);
        }

        StdReturnType getModeGroupShortNames_real(::exm::cfgldr::IConfigLoaderDriver::ShortNames& container) {
            return flatbufferparser.getModeGroupShortNames(container);
        }

        StdReturnType getProcessShortNames_real(::exm::cfgldr::IConfigLoaderDriver::ShortNames& container) {
            return flatbufferparser.getProcessShortNames(container);
        }

    private:
        ::exm::cfgldr::FlatBufferParser flatbufferparser;
};

}
} 


#endif