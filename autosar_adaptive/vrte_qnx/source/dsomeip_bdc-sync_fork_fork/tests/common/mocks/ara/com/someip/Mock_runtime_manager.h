//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

#ifndef ARA_COM_SOMEIP_TESTING_RUNTIME_MANAGER_HPP
#define ARA_COM_SOMEIP_TESTING_RUNTIME_MANAGER_HPP

#include "com-someip/application.h"

#include "gmock/gmock.h"

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class Mock_runtime_manager
{
public:
    MOCK_METHOD1(create_application, std::shared_ptr<application>(ara::core::String));

    MOCK_METHOD0(create_message, std::shared_ptr<message>());

    MOCK_METHOD1(delete_application, void(ara::core::String));
};

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara

#endif // ARA_COM_SOMEIP_TESTING_RUNTIME_MANAGER_HPP
