#ifndef DRIVEUPDATER_C_API_STUBS_HPP
#define DRIVEUPDATER_C_API_STUBS_HPP

#include <deque>
#include <string>

#include "driveupdate.hpp"

struct DriveUpdateCStubState
{
    int initLibResult{0};
    int deinitLibResult{0};
    unsigned int progressValue{0U};
    int resultValue{UPGRADE_SUCCESS};
    std::deque<int> resultSequence{};
    std::deque<unsigned int> progressSequence{};
    std::deque<std::string> imageNameSequence{};
    std::string updatingImageName{"ota-image"};
    int setOwnerResult{0};
    int partitionSyncResult{0};
    int cloneBackPartResult{0};
    int requestStartResult{0};
    std::deque<int> setPartitionResults{};
    std::deque<int> getPartitionResults{};
    std::deque<int> getPartitionValues{};
    int getOwnerFlagResult{0};
    ota_update_owner ownerFlagValue{OTA_SERVICE};
    int checkUpdateResult{0};
    int markOtaSuccessfulResult{0};
    int clearFlagsCallCount{0};
    int setPartitionCallCount{0};
    int lastSetPartitionValue{-1};
    int getPartitionCallCount{0};
    int markOtaSuccessfulCallCount{0};
};

extern DriveUpdateCStubState g_driveUpdateCStubState;

void ResetDriveUpdateCStubState();

#endif
