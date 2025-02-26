//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Mock_IDeserializer.hpp
/// @brief     Declaration/Definition of Mock_IDeserializer
/// @author    crg2fe
//=============================================================================

#ifndef COM_SERIALIZER_TESTING_ISERIALIZER_HPP
#define COM_SERIALIZER_TESTING_ISERIALIZER_HPP

#include "serializer/IDeserializer.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace serializer
{
namespace testing
{
template<typename SampleType_T>
class Mock_IDeserializer : public IDeserializer<SampleType_T>
{
public:
    MOCK_METHOD4_T(deserialize,
                   bool(const uint8_t* receivebuffer, uint32_t length, SampleType_T* objectp, uint32_t* readbytes));
};

} // namespace testing
} // namespace serializer
} // namespace com

#endif // COM_SERIALIZER_TESTING_ISERIALIZER_HPP
