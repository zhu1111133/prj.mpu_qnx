//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/com/mock_fieldsenderdecorator.h
/// @brief     Mock implementation of ara::com::FieldSenderDecorator
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef MOCK_FIELDSENDERDECORATOR_H_INCLUDED
#define MOCK_FIELDSENDERDECORATOR_H_INCLUDED

#include "gmock/gmock.h"

#include "ara/core/future.hpp"
#include "ara/core/promise.hpp"

#include <functional>

namespace ara
{
namespace com
{
namespace mock
{
/// @brief: Mock implementation of ara::com::FieldSenderDecorator
template <typename SampleType_T> class CMockFieldSenderDecorator
{
public:
    MOCK_METHOD1_T(RegisterGetHandler, void(std::function<ara::core::Future<SampleType_T>()> handle));
    MOCK_METHOD1_T(RegisterSetHandler,
                   void(std::function<ara::core::Future<SampleType_T>(const SampleType_T&)> handle));
    MOCK_METHOD1_T(Update, void(const SampleType_T& data));
};
}  // namespace mock

}  // namespace com

}  // namespace ara

#endif  // MOCK_FIELDSENDERDECORATOR_H_INCLUDED
