// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#ifndef ARA_TSYNC_TIMEBASEWRITERFACTORYMOCK_H_
#define ARA_TSYNC_TIMEBASEWRITERFACTORYMOCK_H_

#include "SharedMemTimeBaseWriterMock.h"
#include <ara/core/string_view.h>
#include <gmock/gmock.h>
#include <memory>


namespace ara {
namespace tsync {

class TimeBaseWriterFactoryMock final {
public:
    TimeBaseWriterFactoryMock() {
        ON_CALL(*this, Create).
            WillByDefault([](ara::core::StringView name, std::size_t max_size, bool is_owner) {return std::make_unique<::testing::NiceMock<SharedMemTimeBaseWriterMock>>(name, max_size, is_owner);});
    }
    
    ~TimeBaseWriterFactoryMock() = default;
    
    MOCK_METHOD3(Create, std::unique_ptr<ITimeBaseWriter>(ara::core::StringView, std::size_t, bool));
};


}  // namespace tsync
}  // namespace ara


#endif // ARA_TSYNC_TIMEBASEWRITERFACTORYMOCK_H_