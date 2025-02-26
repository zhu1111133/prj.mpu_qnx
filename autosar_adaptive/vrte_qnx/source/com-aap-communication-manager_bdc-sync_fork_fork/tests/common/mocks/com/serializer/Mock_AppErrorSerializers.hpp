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

#ifndef COM_SERIALIZER_MOCK_APPERRORSERIALIZERS_HPP
#define COM_SERIALIZER_MOCK_APPERRORSERIALIZERS_HPP

#include <gmock/gmock.h>

namespace com
{
namespace serializer
{
static constexpr uint32_t minBufferSize = 19U;
struct AppError
{
    uint64_t domain;
    int32_t code;
};

namespace mock
{
class Mock_AppErrorSerializers
{
public:
    Mock_AppErrorSerializers()
    {
    }

    MOCK_METHOD(bool, appErrorSerialize, (AppError, uint8_t[], const uint32_t));
    MOCK_METHOD(bool, appErrorDeserialize, (AppError&, const uint8_t[], const uint32_t, uint32_t&));
};

} // namespace mock
} // namespace serializer
} // namespace com

#endif
