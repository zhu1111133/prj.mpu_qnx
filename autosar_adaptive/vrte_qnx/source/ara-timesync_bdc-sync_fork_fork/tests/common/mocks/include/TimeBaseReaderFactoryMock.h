// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#ifndef ARA_TSYNC_TIMEBASEREADERFACTORYMOCK_H_
#define ARA_TSYNC_TIMEBASEREADERFACTORYMOCK_H_

#include "SharedMemTimeBaseReaderMock.h"
#include <ara/core/string_view.h>
#include <gmock/gmock.h>
#include <memory>


namespace ara {
namespace tsync {

class TimeBaseReaderFactoryMock final {
public:
    TimeBaseReaderFactoryMock() {
        ON_CALL(*this, Create).
            WillByDefault([](ara::core::StringView name, std::size_t max_size) {return std::make_unique<::testing::NiceMock<SharedMemTimeBaseReaderMock>>(name, max_size);});
    }
    
    ~TimeBaseReaderFactoryMock() = default;
    
    MOCK_METHOD2(Create, std::unique_ptr<ITimeBaseReader>(ara::core::StringView, std::size_t));
};


}  // namespace tsync
}  // namespace ara


#endif // ARA_TSYNC_TIMEBASEREADERFACTORYMOCK_H_