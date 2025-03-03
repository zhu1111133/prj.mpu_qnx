//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      mock_ISkeletonField.hpp
/// @brief     Declaration/Definition of mock_ISkeletonField
/// @author    crg2fe
//=============================================================================

#ifndef ARA_COM_TESTING_MOCK_ISKELETON_FIELD_HPP
#define ARA_COM_TESTING_MOCK_ISKELETON_FIELD_HPP

#include "ara/com/ISkeletonField.hpp"

#include "gmock/gmock.h"

namespace ara
{
namespace com
{
namespace testing
{
template <typename FieldType_T> class mock_ISkeletonField : public ISkeletonField<FieldType_T>
{
public:
    using FieldType = FieldType_T;

    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());
    MOCK_METHOD0_T(Offer, ara::core::Result<void>());
    MOCK_METHOD0_T(StopOffer, void());
    MOCK_METHOD0_T(checkFieldReady, ara::core::Result<void>());

    MOCK_METHOD1_T(RegisterGetHandler,
                   ara::core::Result<void>(std::function<ara::core::Future<FieldType>()> getHandler));
    MOCK_METHOD1_T(
        RegisterSetHandler,
        ara::core::Result<void>(std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler));
    MOCK_METHOD1_T(Update, ara::core::Result<void>(const FieldType& value));
};

}  // namespace testing
}  // namespace com
}  // namespace ara

#endif  // ARA_COM_TESTING_MOCK_ISKELETON_FIELD_HPP