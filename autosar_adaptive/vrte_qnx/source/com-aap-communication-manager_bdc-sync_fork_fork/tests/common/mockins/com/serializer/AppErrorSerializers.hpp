//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO CORPORATION and ETAS GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and ETAS GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

#ifndef COM_SERIALIZER_APPERRORSERIALIZERS_HPP
#define COM_SERIALIZER_APPERRORSERIALIZERS_HPP

#include "mocks/com/serializer/Mock_AppErrorSerializers.hpp"

namespace com
{
namespace serializer
{
namespace mock
{
/** @brief Pointer for redirection to the actual mock object. */
extern Mock_AppErrorSerializers* MockAppErrorSerializers;

} // namespace mock

static inline bool appErrorSerialize(AppError appError, uint8_t buffer[], const uint32_t bufferSize)
{
    return mock::MockAppErrorSerializers->appErrorSerialize(appError, buffer, bufferSize);
}

static inline bool appErrorDeserialize(AppError& appError,
                                       const uint8_t buffer[],
                                       const uint32_t bufferSize,
                                       uint32_t& readbytes)
{
    return mock::MockAppErrorSerializers->appErrorDeserialize(appError, buffer, bufferSize, readbytes);
}

} // namespace serializer
} // namespace com

#endif
