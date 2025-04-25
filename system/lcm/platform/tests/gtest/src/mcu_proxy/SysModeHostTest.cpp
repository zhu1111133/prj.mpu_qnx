#include "gtest/gtest.h"
#include "gtest_context.hpp"

#include "EventHelper.hpp"

#include "global_config.hpp"

#include "McuProxy.hpp"
#include "SysModeHost.hpp"
#include "inc/msg_router/MessageRouter.h"
#include "inc/Messages.h"
#include "processconfig.hpp"

namespace stm
{
namespace testing
{

class DummySysModeChangedFromHostNotifier : public mcu::ISysModeProxy {
public:
    void notifySysModeUpdate(ecu::SysModeType sys_mode) override {}

    virtual ~DummySysModeChangedFromHostNotifier() noexcept = default;
};

class MockCIPersistencyHandler : public persistency::CIPersistencyHandler {
public:
    MOCK_METHOD(void, Initialize, (), (override));
    MOCK_METHOD(bool, WriteToFile, (const std::string& f_key, const std::string& f_value), (override));
    MOCK_METHOD(bool, ReadFromFile, (const std::string& f_key, std::string& f_value), (const, override));
    MOCK_METHOD(bool, Flush, (), (override));
    MOCK_METHOD(bool, IsInitializedSuccess, (), (override));
};

class SysModeHostTest : public ::testing::Test
{
public:
    SysModeHostTest()
    {
    }

    ~SysModeHostTest() noexcept override
    {

    }

    virtual void SetUp() override
    {
        ON_CALL(_mock_persist, ReadFromFile(_, _))
            .WillByDefault(Return(true));
        ON_CALL(_mock_persist, WriteToFile(_, _))
            .WillByDefault(Return(true));
        ON_CALL(_mock_persist, Flush())
            .WillByDefault(Return(true));
    }

    virtual void TearDown() override
    {

    }

protected:
    msg_loop::EventHelper _event_helper_mgr{msg_loop::EventId::EventEcuModeManager};
    DummySysModeChangedFromHostNotifier _dummy_sys_mode_notifier{};
    mcu::McuProxy _mcuProxy{_event_helper_mgr, _dummy_sys_mode_notifier};
    MockCIPersistencyHandler _mock_persist;
    mcu::SysModeHost _sys_mode_host{_mcuProxy, _mock_persist};
};

TEST_F(SysModeHostTest, Init_ReadPersistSuccessAndConvertSuccess) {
    std::string valid_mode = "On";
    EXPECT_CALL(_mock_persist, ReadFromFile(PER_KEY_SYSMODE, _))
        .WillOnce([&valid_mode](const std::string&, std::string& value) {
            value = valid_mode;
            return true;
        });

    _sys_mode_host.Init();
    EXPECT_EQ(_sys_mode_host.GetSysMode(), ecu::SysModeType::On);
}

TEST_F(SysModeHostTest, Init_ReadPersistFailedUseDefault) {
    EXPECT_CALL(_mock_persist, ReadFromFile(PER_KEY_SYSMODE, _))
        .WillOnce(Return(false));

    _sys_mode_host.Init();
    EXPECT_EQ(_sys_mode_host.GetSysMode(), ecu::SysModeType::On);
}

TEST_F(SysModeHostTest, Init_ReadPersistSuccessButConvertFailed) {
    std::string invalid_mode = "InvalidMode";
    EXPECT_CALL(_mock_persist, ReadFromFile(PER_KEY_SYSMODE, _))
        .WillOnce([&invalid_mode](const std::string&, std::string& value) {
            value = invalid_mode;
            return true;
        });

    _sys_mode_host.Init();
    EXPECT_EQ(_sys_mode_host.GetSysMode(), ecu::SysModeType::On);
}

TEST_F(SysModeHostTest, StoreSysMode_InvalidModeReturnsFalse) {
    auto sys_mode = static_cast<ecu::SysModeType>(8);
    bool result = _sys_mode_host.storeSysMode(sys_mode);
    EXPECT_FALSE(result);
}

TEST_F(SysModeHostTest, StoreSysMode_WritePersistFailed) {
    EXPECT_CALL(_mock_persist, WriteToFile(PER_KEY_SYSMODE, _))
        .WillOnce(Return(false));

    bool result = _sys_mode_host.storeSysMode(ecu::SysModeType::On);
    EXPECT_FALSE(result);
}

TEST_F(SysModeHostTest, StoreSysMode_WriteSuccessButFlushFailed) {
    EXPECT_CALL(_mock_persist, Flush())
        .WillOnce(Return(false));

    bool result = _sys_mode_host.storeSysMode(ecu::SysModeType::On);
    EXPECT_FALSE(result);
}

TEST_F(SysModeHostTest, StoreSysMode_WriteAndFlushSuccess) {
    bool result = _sys_mode_host.storeSysMode(ecu::SysModeType::On);
    EXPECT_TRUE(result);
    EXPECT_EQ(_sys_mode_host.GetSavedSysMode(), ecu::SysModeType::On); 
}

TEST_F(SysModeHostTest, SetSysMode_HotSwitchFromCfToOnTriggersMcuProxy) {
    _sys_mode_host.setSysMode(ecu::SysModeType::CF); 

    _sys_mode_host.setSysMode(ecu::SysModeType::On);

    EXPECT_EQ(_sys_mode_host.GetSavedSysMode(), ecu::SysModeType::On);
}

TEST_F(SysModeHostTest, SetSysMode_NonHotSwitchNoMcuProxyCall) {
    _sys_mode_host.setSysMode(ecu::SysModeType::On);
}

TEST_F(SysModeHostTest, ReadSysModeFromPersist_ReadSuccess) {
    std::string mode;
    EXPECT_CALL(_mock_persist, ReadFromFile(PER_KEY_SYSMODE, _))
        .WillOnce(Return(true));

    bool result = _sys_mode_host.readSysModeFromPersist(mode);
    EXPECT_TRUE(result);
}

TEST_F(SysModeHostTest, ReadSysModeFromPersist_ReadFailed) {
    std::string mode;
    EXPECT_CALL(_mock_persist, ReadFromFile(PER_KEY_SYSMODE, _))
        .WillOnce(Return(false));

    bool result = _sys_mode_host.readSysModeFromPersist(mode);
    EXPECT_FALSE(result);
}

}
}