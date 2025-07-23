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

#ifndef COM_SERIALIZER_ISERIALIZER_HPP
#define COM_SERIALIZER_ISERIALIZER_HPP

#include "gmock/gmock.h"

namespace com
{
namespace serializer
{
inline namespace mockin
{
template<typename SampleType_T>
class ISerializer
{
public:
    MOCK_METHOD1_T(computeSerializedSize, uint32_t(const SampleType_T* objectp));
    MOCK_METHOD3_T(serialize, bool(uint8_t* targetbuffer, uint32_t maxsize, const SampleType_T* objectp));
};

} // namespace mockin
} // namespace serializer
} // namespace com

#endif
