// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================

#include "tsync-utility-lib/TimeBaseReaderFactory.h"
#include "tsync-utility-lib/SharedMemTimeBaseReader.h"
#include "mocks/include/SharedMemTimeBaseReaderMock.h"
#include "mocks/include/TimeBaseReaderFactoryMock.h"


namespace ara {
namespace tsync {

extern std::unique_ptr<TimeBaseReaderFactoryMock> reader_factory_mock;
bool reader_factory_mock_return_real_reader = false;

std::unique_ptr<ITimeBaseReader> TimeBaseReaderFactory::Create(ara::core::StringView name, std::size_t max_size) {
    if(reader_factory_mock_return_real_reader) {
        return std::make_unique<SharedMemTimeBaseReader>(name, max_size);
    } else {
        return reader_factory_mock->Create(name, max_size);
    }
}

}  // namespace tsync
}  // namespace ara
