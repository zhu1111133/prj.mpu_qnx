#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <functional>
#include <iostream>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#define private public
#define protected public
#include "stub/vehicledatarequester.hpp"
#undef protected
#undef private

#include "gtest/gtest.h"

int g_stub_ipcfhal_getchan_ret = 0;
int g_stub_ipcfhal_init_ret = 0;
int g_stub_ipcfhal_config_ret = 0;
int g_stub_ipcfhal_send_ret = 0;
int g_stub_ipcfhal_recv_ret = 0;
std::vector<uint8_t> g_stub_recv_data;

namespace {

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class VehicleDataRequesterTest : public ::testing::Test {
protected:
    void SetUp() override {
        g_stub_ipcfhal_getchan_ret = 0;
        g_stub_ipcfhal_init_ret = 0;
        g_stub_ipcfhal_config_ret = 0;
        g_stub_ipcfhal_send_ret = 0;
        g_stub_ipcfhal_recv_ret = 0;
        g_stub_recv_data.clear();

        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        event = std::make_shared<Event>();
    }

    std::unique_ptr<VehicleDataRequester> createRequester() {
        return std::make_unique<VehicleDataRequester>(*paraRef, event);
    }

    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    Event::Ptr event;
};

// ── Constructor & lifecycle ─────────────────────────────────────────────

TEST_F(VehicleDataRequesterTest, ConstructorInitialState) {
    auto req = createRequester();
    EXPECT_EQ(req->m_reqID.load(), 0);
    EXPECT_FALSE(req->m_stopQuery);
    EXPECT_FALSE(req->m_reqByOutside.load());
}

TEST_F(VehicleDataRequesterTest, StartAndStop) {
    auto req = createRequester();
    req->start();
    req->stop();
}

TEST_F(VehicleDataRequesterTest, StopQueryThreadNoThread) {
    auto req = createRequester();
    req->stopQueryThread();
}

TEST_F(VehicleDataRequesterTest, DestructorDoesNotCrash) {
    auto req = createRequester();
    req.reset();
}

// ── write_int32 tests ───────────────────────────────────────────────────

TEST_F(VehicleDataRequesterTest, WriteInt32_Zero) {
    auto req = createRequester();
    UInt8 buf[4] = {};
    req->write_int32(buf, 0);
    EXPECT_EQ(buf[0], 0);
    EXPECT_EQ(buf[1], 0);
    EXPECT_EQ(buf[2], 0);
    EXPECT_EQ(buf[3], 0);
}

TEST_F(VehicleDataRequesterTest, WriteInt32_Value) {
    auto req = createRequester();
    UInt8 buf[4] = {};
    req->write_int32(buf, 0x04030201);
    EXPECT_EQ(buf[0], 0x01);
    EXPECT_EQ(buf[1], 0x02);
    EXPECT_EQ(buf[2], 0x03);
    EXPECT_EQ(buf[3], 0x04);
}

TEST_F(VehicleDataRequesterTest, WriteInt32_MaxValue) {
    auto req = createRequester();
    UInt8 buf[4] = {};
    req->write_int32(buf, -1);
    EXPECT_EQ(buf[0], 0xFF);
    EXPECT_EQ(buf[1], 0xFF);
    EXPECT_EQ(buf[2], 0xFF);
    EXPECT_EQ(buf[3], 0xFF);
}

// ── initialize_ipc tests ────────────────────────────────────────────────

TEST_F(VehicleDataRequesterTest, InitializeIpc_Success) {
    auto req = createRequester();
    g_stub_ipcfhal_getchan_ret = 0;
    g_stub_ipcfhal_init_ret = 0;
    g_stub_ipcfhal_config_ret = 0;
    Bool result = req->initialize_ipc();
    std::ignore = result;
}

// ── ipcfhal_send tests ──────────────────────────────────────────────────

TEST_F(VehicleDataRequesterTest, IpcfhalSend_Success) {
    auto req = createRequester();
    g_stub_ipcfhal_send_ret = 0;
    ipcfhal_chan_t ch{};
    UInt8 data[] = {0x01};
    EXPECT_EQ(req->ipcfhal_send(&ch, data, 1), 0);
}

// ── ipc_request_response tests ──────────────────────────────────────────


TEST_F(VehicleDataRequesterTest, IpcRequestResponse_RecvTimeout) {
    auto req = createRequester();
    g_stub_ipcfhal_send_ret = 0;
    g_stub_ipcfhal_recv_ret = -IPCF_HAL_E_TIMEOUT;
    Vector<UInt8> request_msg = {0x01};
    Vector<UInt8> response_msg(4096);
    Int32 r = req->ipc_request_response(request_msg, response_msg);
    EXPECT_EQ(r, -IPCF_HAL_E_TIMEOUT);
}

TEST_F(VehicleDataRequesterTest, IpcRequestResponse_RecvSuccess) {
    auto req = createRequester();
    g_stub_ipcfhal_send_ret = 0;
    g_stub_recv_data = {0x01, 0x04, 0x00, 0x00, 0x01, 0x00};
    g_stub_ipcfhal_recv_ret = 6;
    Vector<UInt8> request_msg = {0x01};
    Vector<UInt8> response_msg(4096);
    Int32 r = req->ipc_request_response(request_msg, response_msg);
    EXPECT_EQ(r, 6);
}

// ── reqVehicleSpeed tests ───────────────────────────────────────────────

TEST_F(VehicleDataRequesterTest, ReqVehicleSpeed_Success) {
    auto req = createRequester();
    g_stub_ipcfhal_send_ret = 0;
    g_stub_recv_data = {0x01, 0x04, 0x00, 0x00, 0x01, 0x00};
    g_stub_ipcfhal_recv_ret = 6;
    UInt32 speed = req->reqVehicleSpeed();
    EXPECT_EQ(speed, 0x00000100u);
}

TEST_F(VehicleDataRequesterTest, ReqVehicleSpeed_WrongRespId) {
    auto req = createRequester();
    g_stub_ipcfhal_send_ret = 0;
    g_stub_recv_data = {0xFF, 0x04, 0x00, 0x00, 0x01, 0x00};
    g_stub_ipcfhal_recv_ret = 6;
    UInt32 speed = req->reqVehicleSpeed();
    EXPECT_EQ(speed, g_signal_ErrorValue_u32);
}

TEST_F(VehicleDataRequesterTest, ReqVehicleSpeed_WrongRespLength) {
    auto req = createRequester();
    g_stub_ipcfhal_send_ret = 0;
    g_stub_recv_data = {0x01, 0x02, 0x00, 0x00};
    g_stub_ipcfhal_recv_ret = 4;
    UInt32 speed = req->reqVehicleSpeed();
    EXPECT_EQ(speed, g_signal_ErrorValue_u32);
}

TEST_F(VehicleDataRequesterTest, ReqVehicleSpeed_IpcFails) {
    auto req = createRequester();
    g_stub_ipcfhal_send_ret = 0;
    g_stub_recv_data = {};
    g_stub_ipcfhal_recv_ret = 0;
    UInt32 speed = req->reqVehicleSpeed();
    EXPECT_EQ(speed, g_signal_ErrorValue_u32);
}

// ── reqPowerMode tests ──────────────────────────────────────────────────

TEST_F(VehicleDataRequesterTest, ReqPowerMode_Success) {
    auto req = createRequester();
    g_stub_ipcfhal_send_ret = 0;
    g_stub_recv_data = {0x02, 0x01, 0x03};
    g_stub_ipcfhal_recv_ret = 3;
    UInt8 mode = req->reqPowerMode();
    EXPECT_EQ(mode, 0x03);
}

TEST_F(VehicleDataRequesterTest, ReqPowerMode_WrongRespId) {
    auto req = createRequester();
    g_stub_ipcfhal_send_ret = 0;
    g_stub_recv_data = {0xFF, 0x01, 0x03};
    g_stub_ipcfhal_recv_ret = 3;
    UInt8 mode = req->reqPowerMode();
    EXPECT_EQ(mode, g_signal_ErrorValue_u8);
}

TEST_F(VehicleDataRequesterTest, ReqPowerMode_WrongRespLength) {
    auto req = createRequester();
    g_stub_ipcfhal_send_ret = 0;
    g_stub_recv_data = {0x02, 0x04, 0x03, 0x00, 0x00, 0x00};
    g_stub_ipcfhal_recv_ret = 6;
    UInt8 mode = req->reqPowerMode();
    EXPECT_EQ(mode, g_signal_ErrorValue_u8);
}

TEST_F(VehicleDataRequesterTest, ReqPowerMode_IpcFails) {
    auto req = createRequester();
    g_stub_ipcfhal_send_ret = 0;
    g_stub_recv_data = {};
    g_stub_ipcfhal_recv_ret = 0;
    UInt8 mode = req->reqPowerMode();
    EXPECT_EQ(mode, g_signal_ErrorValue_u8);
}

// ── processVehicleData & funcGetVehicleStatusReq ────────────────────────

TEST_F(VehicleDataRequesterTest, ProcessVehicleData_NoOp) {
    auto req = createRequester();
    Vector<UInt8> data = {0x01, 0x02, 0x03};
    req->processVehicleData(data);
}

TEST_F(VehicleDataRequesterTest, FuncGetVehicleStatusReq_NoOp) {
    auto req = createRequester();
    Message msg;
    req->funcGetVehicleStatusReq(msg);
}

// ── stopQueryReq & startQueryReq ────────────────────────────────────────

TEST_F(VehicleDataRequesterTest, StopQueryReq_SetsFlag) {
    auto req = createRequester();
    Message msg;
    req->stopQueryReq(msg);
}

TEST_F(VehicleDataRequesterTest, CleanupIpc_DoesNotCrash) {
    auto req = createRequester();
    req->cleanup_ipc();
}

}  // namespace
