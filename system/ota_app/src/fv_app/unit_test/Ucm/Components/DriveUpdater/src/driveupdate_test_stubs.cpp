#include <algorithm>
#include <cstring>

#include "stub/driveupdate_c_api_stubs.hpp"

DriveUpdateCStubState g_driveUpdateCStubState;

void ResetDriveUpdateCStubState()
{
    g_driveUpdateCStubState = {};
}

extern "C" int otaInitLib()
{
    return g_driveUpdateCStubState.initLibResult;
}

extern "C" int otaDeinitLib()
{
    return g_driveUpdateCStubState.deinitLibResult;
}

extern "C" unsigned int otaGetProgress()
{
    if (!g_driveUpdateCStubState.progressSequence.empty()) {
        const unsigned int value = g_driveUpdateCStubState.progressSequence.front();
        g_driveUpdateCStubState.progressSequence.pop_front();
        return value;
    }
    return g_driveUpdateCStubState.progressValue;
}

extern "C" int otaGetResult()
{
    if (!g_driveUpdateCStubState.resultSequence.empty()) {
        const int value = g_driveUpdateCStubState.resultSequence.front();
        g_driveUpdateCStubState.resultSequence.pop_front();
        return value;
    }
    return g_driveUpdateCStubState.resultValue;
}

extern "C" void otaGetUpdatingImageName(char* buffer, std::size_t size)
{
    if (buffer == nullptr || size == 0U) {
        return;
    }
    if (!g_driveUpdateCStubState.imageNameSequence.empty()) {
        const std::string& name = g_driveUpdateCStubState.imageNameSequence.front();
        std::strncpy(buffer, name.c_str(), size - 1U);
        buffer[size - 1U] = '\0';
        g_driveUpdateCStubState.imageNameSequence.pop_front();
        return;
    }
    std::strncpy(buffer, g_driveUpdateCStubState.updatingImageName.c_str(), size - 1U);
    buffer[size - 1U] = '\0';
}

extern "C" int ota_set_owner(ota_update_owner)
{
    return g_driveUpdateCStubState.setOwnerResult;
}

extern "C" int otaPartitionSync()
{
    return g_driveUpdateCStubState.partitionSyncResult;
}

extern "C" int otaCloneBackPart(int)
{
    return g_driveUpdateCStubState.cloneBackPartResult;
}

extern "C" int otaRequestStart(const char*, ota_update_owner)
{
    return g_driveUpdateCStubState.requestStartResult;
}

extern "C" int otaSetPartition(std::uint8_t value)
{
    ++g_driveUpdateCStubState.setPartitionCallCount;
    g_driveUpdateCStubState.lastSetPartitionValue = value;
    if (!g_driveUpdateCStubState.setPartitionResults.empty()) {
        const int result = g_driveUpdateCStubState.setPartitionResults.front();
        g_driveUpdateCStubState.setPartitionResults.pop_front();
        return result;
    }
    return 0;
}

extern "C" int otaGetPartition(std::uint8_t* active)
{
    ++g_driveUpdateCStubState.getPartitionCallCount;
    int result = 0;
    if (!g_driveUpdateCStubState.getPartitionResults.empty()) {
        result = g_driveUpdateCStubState.getPartitionResults.front();
        g_driveUpdateCStubState.getPartitionResults.pop_front();
    }
    if (result == 0 && active != nullptr) {
        int value = 0;
        if (!g_driveUpdateCStubState.getPartitionValues.empty()) {
            value = g_driveUpdateCStubState.getPartitionValues.front();
            g_driveUpdateCStubState.getPartitionValues.pop_front();
        }
        *active = static_cast<std::uint8_t>(value);
    }
    return result;
}

extern "C" int otaGetOwnerFlag(ota_update_owner* owner)
{
    if (owner != nullptr) {
        *owner = g_driveUpdateCStubState.ownerFlagValue;
    }
    return g_driveUpdateCStubState.getOwnerFlagResult;
}

extern "C" int otaCheckUpdate()
{
    return g_driveUpdateCStubState.checkUpdateResult;
}

extern "C" int otaMarkOTASuccessful()
{
    ++g_driveUpdateCStubState.markOtaSuccessfulCallCount;
    return g_driveUpdateCStubState.markOtaSuccessfulResult;
}

extern "C" void otaClearFlags()
{
    ++g_driveUpdateCStubState.clearFlagsCallCount;
}
