//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Mock_ISerializer.hpp
/// @brief     Declaration/Definition of Mock_ISerializer
/// @author    crg2fe
//=============================================================================

#ifndef COM_SERIALIZER_TESTING_IDESERIALIZER_HPP
#define COM_SERIALIZER_TESTING_IDESERIALIZER_HPP

#include "serializer/ISerializer.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace serializer
{
namespace testing
{
template<typename SampleType_T>
class Mock_ISerializer : public ISerializer<SampleType_T>
{
public:
    MOCK_METHOD1_T(computeSerializedSize, uint32_t(const SampleType_T* objectp));
    MOCK_METHOD3_T(serialize, bool(uint8_t* targetbuffer, uint32_t maxsize, const SampleType_T* objectp));
};

} // namespace testing
} // namespace serializer
} // namespace com

#endif // COM_SERIALIZER_TESTING_IDESERIALIZER_HPP
