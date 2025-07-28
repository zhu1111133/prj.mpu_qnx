//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/utilities/mock_ofstream.hpp
/// @brief     Mock class to replace std::ofstream
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_OFSTREAM_HPP_INCLUDED
#define MOCK_OFSTREAM_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

class MockOfStream
{
public:
    MOCK_METHOD2(ofstreamConstructor, void(const char*, std::ios_base::openmode));
    MOCK_CONST_METHOD1(write, void(const std::string));
    MOCK_METHOD0(endl, void());
    MOCK_METHOD0(flush, void());
    MOCK_METHOD0(close, void());
};

MockOfStream* g_MockOfStreamPtr = nullptr;

CREATE_MOCK_INSTANCE(MockOfStream, g_MockOfStreamPtr);

namespace std
{

class ofstreamMock
{
public:
    ofstreamMock() = default;
    ofstreamMock(const char* s, ios_base::openmode mode)
    {
        g_MockOfStreamPtr->ofstreamConstructor(s, mode);
    };
    ~ofstreamMock()                   = default;
    ofstreamMock(const ofstreamMock&) = default;
    ofstreamMock(ofstreamMock&&)      = default;
    ofstreamMock&        operator=(const ofstreamMock&) = default;
    ofstreamMock&        operator=(ofstreamMock&&) = default;
    friend ofstreamMock& operator<<(ofstreamMock& os, const std::string str);
    void                 flush()
    {
        g_MockOfStreamPtr->flush();
    }
    void close()
    {
        g_MockOfStreamPtr->close();
    }
};

ofstreamMock& operator<<(ofstreamMock& os, const std::string str)
{
    if (str == "\n")
    {
        g_MockOfStreamPtr->endl();
    }
    else
    {
        g_MockOfStreamPtr->write(str);
    }
    return os;
}

ofstreamMock coutMock;

}  // namespace std

#endif  // MOCK_OFSTREAM_HPP_INCLUDED
