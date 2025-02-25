#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "DiagIncHandler.h"
#include "DiagMcuHandlers.h"
#include "Dispatcher.h"

using ::testing::_;
using ::testing::Return;

using namespace Diag::MDiag;
using namespace Diag::MDiag::Mcu;

class DiagMasterMcuHandlerTest : public ::testing::Test {
protected:
    void SetUp() override {
    }

    void TearDown() override {
    }
};

TEST_F(DiagMasterMcuHandlerTest, HandleReadDidRequestSuccess) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers  handler;

    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;

    std::vector<uint8_t> expected_response = {0x10, 0x20, 0x30};
    auto messageID = std::make_tuple(DIAG_SID_READ_DID_REQUEST, 0u, 0u);
    handler.setMessageId(messageID);
    SendIncStatus status = SendIncStatus::POSITIVE_RESP;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(testing::DoAll(testing::SetArgReferee<3>(expected_response), Return(status)));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, expected_response);
}

TEST_F(DiagMasterMcuHandlerTest, HandleReadDidRequestFailure) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;
    SendIncStatus status = SendIncStatus::FAILURE;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(Return(status));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST_F(DiagMasterMcuHandlerTest, HandleWriteDidRequestSuccess) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;

    std::vector<uint8_t> expected_response = {0x10, 0x20, 0x30};
    auto messageID = std::make_tuple(DIAG_SID_WRITE_DID_REQUEST, 0u, 0u);
    handler.setMessageId(messageID);
    SendIncStatus status = SendIncStatus::POSITIVE_RESP;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(testing::DoAll(testing::SetArgReferee<3>(expected_response), Return(status)));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, expected_response);
}

TEST_F(DiagMasterMcuHandlerTest, HandleWriteDidRequestFailure) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;
    SendIncStatus status = SendIncStatus::FAILURE;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(Return(status));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST_F(DiagMasterMcuHandlerTest, HandleRoutineRequestSuccess) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;

    std::vector<uint8_t> expected_response = {0x10, 0x20, 0x30};
    auto messageID = std::make_tuple(DIAG_SIDROUTINE_REQUEST, 0u, 0u);
    handler.setMessageId(messageID);
    SendIncStatus status = SendIncStatus::POSITIVE_RESP;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(testing::DoAll(testing::SetArgReferee<3>(expected_response), Return(status)));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, expected_response);
}

TEST_F(DiagMasterMcuHandlerTest, HandleRoutineRequestFailure) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;
    SendIncStatus status = SendIncStatus::FAILURE;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(Return(status));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST_F(DiagMasterMcuHandlerTest, HandleClearDiagnosticSuccess) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;

    std::vector<uint8_t> expected_response = {0x10, 0x20, 0x30};
    auto messageID = std::make_tuple(DIAG_SID_ClearDiagnosticInfo, 0u, 0u);
    handler.setMessageId(messageID);
    SendIncStatus status = SendIncStatus::POSITIVE_RESP;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(testing::DoAll(testing::SetArgReferee<3>(expected_response), Return(status)));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, expected_response);
}

TEST_F(DiagMasterMcuHandlerTest, HandleClearDiagnosticFailure) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;
    SendIncStatus status = SendIncStatus::FAILURE;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(Return(status));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST_F(DiagMasterMcuHandlerTest, HandleCommunicationCtrlSuccess) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;

    std::vector<uint8_t> expected_response = {0x10, 0x20, 0x30};
    auto messageID = std::make_tuple(DIAG_SID_CommunicationCtrl, 0u, 0u);
    handler.setMessageId(messageID);
    SendIncStatus status = SendIncStatus::POSITIVE_RESP;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(testing::DoAll(testing::SetArgReferee<3>(expected_response), Return(status)));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, expected_response);
}

TEST_F(DiagMasterMcuHandlerTest, HandleCommunicationCtrlFailure) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;
    SendIncStatus status = SendIncStatus::FAILURE;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(Return(status));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST_F(DiagMasterMcuHandlerTest, HandleControlDTCSuccess) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;

    std::vector<uint8_t> expected_response = {0x10, 0x20, 0x30};
    auto messageID = std::make_tuple(DIAG_SID_ControlDTCSetting, 0u, 0u);
    handler.setMessageId(messageID);
    SendIncStatus status = SendIncStatus::POSITIVE_RESP;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(testing::DoAll(testing::SetArgReferee<3>(expected_response), Return(status)));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, expected_response);
}

TEST_F(DiagMasterMcuHandlerTest, HandleControlDTCFailure) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;
    SendIncStatus status = SendIncStatus::FAILURE;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(Return(status));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST_F(DiagMasterMcuHandlerTest, HandlereportDTCSuccess) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;

    std::vector<uint8_t> expected_response = {0x10, 0x20, 0x30};
    auto messageID = std::make_tuple(DIAG_SID_reportDTCByStatusMask, 0u, 0u);
    handler.setMessageId(messageID);
    SendIncStatus status = SendIncStatus::POSITIVE_RESP;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(testing::DoAll(testing::SetArgReferee<3>(expected_response), Return(status)));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, expected_response);
}

TEST_F(DiagMasterMcuHandlerTest, HandlereportDTCNRC) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;

    std::vector<uint8_t> expected_response = {0x10, 0x20, 0x30};
    auto messageID = std::make_tuple(DIAG_SID_reportDTCByStatusMask, 0u, 0u);
    handler.setMessageId(messageID);
    SendIncStatus status = SendIncStatus::NEGATIVE_RESP;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(testing::DoAll(testing::SetArgReferee<3>(expected_response), Return(status)));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, expected_response);
}

TEST_F(DiagMasterMcuHandlerTest, HandlereportDTCFailure) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;
    SendIncStatus status = SendIncStatus::FAILURE;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(Return(status));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST_F(DiagMasterMcuHandlerTest, HandleSecRequestSuccess) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;

    std::vector<uint8_t> expected_response = {0x10, 0x20, 0x30};
    auto messageID = std::make_tuple(DIAG_SID_RB_SEC_REQUEST, 0u, 0u);
    handler.setMessageId(messageID);
    SendIncStatus status = SendIncStatus::POSITIVE_RESP;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(testing::DoAll(testing::SetArgReferee<3>(expected_response), Return(status)));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, expected_response);
}

TEST_F(DiagMasterMcuHandlerTest, HandleSecRequestFailure) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;
    SendIncStatus status = SendIncStatus::FAILURE;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(Return(status));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST_F(DiagMasterMcuHandlerTest, HandleSecRequestFailure2) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;
    SendIncStatus status = SendIncStatus::NEGATIVE_RESP;
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(Return(status));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST_F(DiagMasterMcuHandlerTest, HandleSecRequestFailure3) {
    Diag::MDiag::Mcu::DiagMasterMcuHandlers handler;
    T_VdfPayload vendor_request = {0x01, 0x02};
    T_VdfPayload vendor_response;
    SendIncStatus status = static_cast<SendIncStatus>(10);
    EXPECT_CALL(DiagIncHandler::getInstance(), sendIncMsg(_, _, _, _))
        .WillOnce(Return(status));

    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}