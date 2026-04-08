#include <memory>

#include "stub/api_drive.h"
#include "gtest/gtest.h"

namespace {

using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DummyDataMgr;
using bosch::bsw::ucm::DummyPersistence;
using bosch::bsw::ucm::api::updateHsmBak;
using bosch::bsw::swupdate::log::Logger;

struct ApiDriveStubState
{
    int getFileLockResult{0};
    int putFileLockResult{0};
    int getPartArrayResult{0};
    int syncBackPartResult{0};
    int syncBackPartCallCount{0};
    int lastSyncCommand{-1};
    update_part_t updatePart{};
};

ApiDriveStubState g_stubState;

void ResetStubState()
{
    g_stubState = {};
}

extern "C" int get_file_lock(char*)
{
    return g_stubState.getFileLockResult;
}

extern "C" int put_file_lock(char*)
{
    return g_stubState.putFileLockResult;
}

extern "C" int ota_get_part_array(update_part_t* updatePart)
{
    if (updatePart != nullptr) {
        *updatePart = g_stubState.updatePart;
    }
    return g_stubState.getPartArrayResult;
}

extern "C" int ota_sync_back_part(int cmd)
{
    g_stubState.lastSyncCommand = cmd;
    ++g_stubState.syncBackPartCallCount;
    return g_stubState.syncBackPartResult;
}

class ApiDriveTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        ResetStubState();
    }

    ComponentParameterRef CreateParaRef()
    {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<DummyPersistence>();
        dataMgr = std::make_shared<DummyDataMgr>();
        return ComponentParameterRef(logger, persistence, dataMgr);
    }

    Logger::Ptr logger;
    DummyPersistence::Ptr persistence;
    DummyDataMgr::Ptr dataMgr;
};

TEST_F(ApiDriveTest, ReturnsFalseWhenLockAcquisitionFails)
{
    g_stubState.getFileLockResult = -1;
    auto paraRef = CreateParaRef();

    EXPECT_FALSE(updateHsmBak(paraRef));
    EXPECT_EQ(g_stubState.syncBackPartCallCount, 0);
}

TEST_F(ApiDriveTest, ReturnsFalseWhenGetPartitionArrayFails)
{
    g_stubState.getPartArrayResult = -1;
    auto paraRef = CreateParaRef();

    EXPECT_FALSE(updateHsmBak(paraRef));
    EXPECT_EQ(g_stubState.syncBackPartCallCount, 0);
}

TEST_F(ApiDriveTest, ReturnsTrueWithoutSyncWhenNoBackupPartitionExists)
{
    g_stubState.updatePart.num = 1;
    g_stubState.updatePart.type[0] = 0;
    g_stubState.updatePart.medium[0] = 0;
    auto paraRef = CreateParaRef();

    EXPECT_TRUE(updateHsmBak(paraRef));
    EXPECT_EQ(g_stubState.syncBackPartCallCount, 0);
}

TEST_F(ApiDriveTest, SyncsBackupPartitionWhenBakNorExists)
{
    g_stubState.updatePart.num = 1;
    g_stubState.updatePart.type[0] = BAK;
    g_stubState.updatePart.medium[0] = OTA_NOR;
    auto paraRef = CreateParaRef();

    EXPECT_TRUE(updateHsmBak(paraRef));
    EXPECT_EQ(g_stubState.syncBackPartCallCount, 1);
    EXPECT_EQ(g_stubState.lastSyncCommand, HSM_M2B_CMD);
}

TEST_F(ApiDriveTest, ReturnsFalseWhenSyncBackupPartitionFails)
{
    g_stubState.updatePart.num = 1;
    g_stubState.updatePart.type[0] = BAK;
    g_stubState.updatePart.medium[0] = OTA_NOR;
    g_stubState.syncBackPartResult = -1;
    auto paraRef = CreateParaRef();

    EXPECT_FALSE(updateHsmBak(paraRef));
    EXPECT_EQ(g_stubState.syncBackPartCallCount, 1);
}

TEST_F(ApiDriveTest, ReturnsTrueEvenWhenPutFileLockFails)
{
    g_stubState.putFileLockResult = -1;
    auto paraRef = CreateParaRef();

    EXPECT_TRUE(updateHsmBak(paraRef));
}

TEST_F(ApiDriveTest, SkipsNonBakOrNonNorPartitions)
{
    g_stubState.updatePart.num = 2;
    g_stubState.updatePart.type[0] = 0;
    g_stubState.updatePart.medium[0] = OTA_NOR;
    g_stubState.updatePart.type[1] = BAK;
    g_stubState.updatePart.medium[1] = 0;
    auto paraRef = CreateParaRef();

    EXPECT_TRUE(updateHsmBak(paraRef));
    EXPECT_EQ(g_stubState.syncBackPartCallCount, 0);
}

TEST_F(ApiDriveTest, SyncSucceedsButPutFileLockFails)
{
    g_stubState.updatePart.num = 1;
    g_stubState.updatePart.type[0] = BAK;
    g_stubState.updatePart.medium[0] = OTA_NOR;
    g_stubState.putFileLockResult = -1;
    auto paraRef = CreateParaRef();

    EXPECT_TRUE(updateHsmBak(paraRef));
    EXPECT_EQ(g_stubState.syncBackPartCallCount, 1);
}

TEST_F(ApiDriveTest, FindsBakNorAmongMultiplePartitions)
{
    g_stubState.updatePart.num = 3;
    g_stubState.updatePart.type[0] = 0;
    g_stubState.updatePart.medium[0] = 0;
    g_stubState.updatePart.type[1] = BAK;
    g_stubState.updatePart.medium[1] = OTA_NOR;
    g_stubState.updatePart.type[2] = 0;
    g_stubState.updatePart.medium[2] = OTA_NOR;
    auto paraRef = CreateParaRef();

    EXPECT_TRUE(updateHsmBak(paraRef));
    EXPECT_EQ(g_stubState.syncBackPartCallCount, 1);
}

TEST_F(ApiDriveTest, EmptyPartitionArraySyncsNothing)
{
    g_stubState.updatePart.num = 0;
    auto paraRef = CreateParaRef();

    EXPECT_TRUE(updateHsmBak(paraRef));
    EXPECT_EQ(g_stubState.syncBackPartCallCount, 0);
}

}  // namespace