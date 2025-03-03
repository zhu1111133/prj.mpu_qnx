// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_CONSUMERTIMEBASEVALIDATIONNOTIFICATIONMOCK_H_
#define ARA_TSYNC_CONSUMERTIMEBASEVALIDATIONNOTIFICATIONMOCK_H_

#include <gmock/gmock.h>

#include "ara/tsync/consumer_time_base_validation_notification.h"

namespace ara {
namespace tsync {

class ConsumerTimeBaseValidationNotificationMock final : public ConsumerTimeBaseValidationNotification {
    MOCK_METHOD1(SetPdelayInitiatorData, void(const PdelayInitiatorMeasurementType&));
    MOCK_METHOD1(SetSlaveTimingData, void(const TimeSlaveMeasurementType&));
};

}  // namespace tsync
}  // namespace ara
#endif  // ARA_TSYNC_CONSUMERTIMEBASEVALIDATIONNOTIFICATIONMOCK_H_
