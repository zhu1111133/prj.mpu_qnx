#include "tc377_handle.hpp"

namespace SecManager {

TC377Handle::TC377Handle(/* args */) {
    SECM_LOG_I() << "Init LifeCycleHandle.";
}

uint8_t TC377Handle::SetJtagPflashPassword(
    const std::vector<uint8_t> &jtag_pwd,
    const std::vector<uint8_t> &pflash_pwd) {
    SECM_LOG_I() << "Set Jtag and Pflash Password";
    return SetJtagPflashPasswordInternal(jtag_pwd, pflash_pwd, SET_PWD_OP);
}

uint8_t TC377Handle::EraseJtagPflashPassword(
    const std::vector<uint8_t> &jtag_pwd,
    const std::vector<uint8_t> &pflash_pwd) {
    SECM_LOG_I() << "Erase Jtag and Pflash Password";
    return SetJtagPflashPasswordInternal(jtag_pwd, pflash_pwd, ERASE_PWD_OP);
}

uint8_t TC377Handle::SetJtagPflashPasswordInternal(
    const std::vector<uint8_t> &jtag_pwd,
    const std::vector<uint8_t> &pflash_pwd, uint8_t op_code) {
    if (jtag_pwd.size() != JTAG_PWD_LENGTH ||
        pflash_pwd.size() != PFLASH_PWD_LENGTH) {
        SECM_LOG_E() << "Size of Jtag and Pflash Password Must Be 32 Bytes";
        return GENERAL_OP_ERR;
    }

    uint32_t res = -1;
    std::vector<uint8_t> resp_data;
    std::vector<uint8_t> req_data(op_code);
    req_data.insert(req_data.end(), jtag_pwd.begin(), jtag_pwd.end());
    req_data.insert(req_data.end(), pflash_pwd.begin(), pflash_pwd.end());
    res = SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
        DESTINATION_TO_TC377,
        static_cast<uint8_t>(
            SecManager::SecServiceIncOperatorTypeId::
                SECSERVICE_INC_SET_JTAG_PFLASH_PASSWORD_REQUEST),
        req_data, resp_data);
    if (res == 0 && resp_data.at(0) == 0) {
        SECM_LOG_I() << "Set Jtag and Pflash Password Successful";
        return GENERAL_OP_SUCCESS;
    }
    SECM_LOG_E() << "Failed to Set Jtag and Pflash Password With Error Code:("
                 << ara::log::HexFormat(resp_data.at(0)) << ")";
    return GENERAL_OP_ERR;
}

uint8_t TC377Handle::GetJtagPflashProtectionStatus() {
    uint32_t res = -1;
    std::vector<uint8_t> resp_data;
    std::vector<uint8_t> req_data{static_cast<uint8_t>(
        SecManager::SecServiceIncOperatorTypeId::
            SECSERVICE_INC_GET_JTAG_PFLASH_STATUS_REQUEST)};
    res = SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
        DESTINATION_TO_TC377,
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_GET_JTAG_PFLASH_STATUS_REQUEST),
        req_data, resp_data);
    if (res == 0 && resp_data.at(0) == 0) {
        SECM_LOG_I() << "Get Jtag and Pflash Protection Status:("
                     << ara::log::HexFormat(resp_data.at(1)) << ")";
        return resp_data.at(1);
    }
    SECM_LOG_E() << "Failed to Get Jtag and Pflash Protection Status";
    return GENERAL_OP_ERR;
}

uint8_t TC377Handle::CheckHSMStatus() {
    uint32_t res = -1;
    std::vector<uint8_t> resp_data;
    std::vector<uint8_t> req_data{
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_CHECK_HSM_STATUS_REQUEST)};
    res = SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
        DESTINATION_TO_TC377,
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_CHECK_HSM_STATUS_REQUEST),
        req_data, resp_data);
    if (res == 0 && resp_data.at(0) == 0) {
        SECM_LOG_I() << "Get HSM Status:("
                     << ara::log::HexFormat(resp_data.at(1)) << ")";
        return resp_data.at(1);
    }
    SECM_LOG_E() << "Failed to Get HSM Status";
    return GENERAL_OP_ERR;
}
}  // namespace SecManager
