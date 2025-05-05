#include "life_cycle_handle.hpp"

namespace SecManager {

LifeCycleHandle::LifeCycleHandle(/* args */)
// : (ara::log::CreateLogger("SecM", "SecManager",
//                                      ara::log::LogLevel::kVerbose))
{
    SECM_LOG_I() << "Init LifeCycleHandle.";
}

bool LifeCycleHandle::CheckReturnFlag(void) {
    uint32_t bank_value = 0;
    constexpr uint32_t bank_index = BANK_OF_RETURN_INDEX;
    uint32_t res = 1;

    res = hb_autosense_read(bank_index, &bank_value);
    std::stringstream data_stream;
    data_stream << "Obtain bank: (" << bank_index << ") value: ("
                << "0x" << std::hex << std::setw(4) << std::setfill('0')
                << bank_value << ") "
                << ((res != 0) ? "failed" : "successfully");
    SECM_LOG_D() << data_stream.str();

    return (((bank_value & MASK_OF_RETURN_BANK) != 0)) ? true : false;
}

LifecycleState LifeCycleHandle::GetLifeCycle(void) {
    uint32_t life_cycle = 0;
    LifecycleState mapped_life_cycle =
        LifecycleState::RB_LIFECYCLE_STATE_INVALID;
    uint32_t res = 1;

    // get life cycle from mcu by EINC interface
    std::vector<uint8_t> resp_data;
    const std::vector<uint8_t> req_data{
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_LIFECYCLE_READ_REQUEST)};
    res = SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
        DESTINATION_TO_MASTERMCU,
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_LIFECYCLE_READ_REQUEST),
        req_data, resp_data);

    if (res == 0 && resp_data.at(0) == 0) {
        SECM_LOG_I() << "lifecycle from MCU: (" << resp_data.at(1) << ")";
        return static_cast<LifecycleState>(resp_data.at(1));
    } else {
        // get life cycle from REE interface supplied by HR
        res = hb_lifecycle_read(&life_cycle);
        if (res != 0) {
            SECM_LOG_E() << "Failed to read lifecycle, res:(" << res << ")";
        } else {
            SECM_LOG_D() << "HR Origin lifecycle: (" << life_cycle << ")";

            switch (life_cycle) {
            case LIFECYCLE_HIP: {
                mapped_life_cycle =
                    LifecycleState::RB_LIFECYCLE_STATE_PRODUCTION;
                break;
            }
            case LIFECYCLE_OHP: {
                mapped_life_cycle = LifecycleState::RB_LIFECYCLE_STATE_CUSTOM;
                break;
            }
            case LIFECYCLE_RKG: {
                mapped_life_cycle = LifecycleState::RB_LIFECYCLE_STATE_INIT;
                break;
            }
            case LIFECYCLE_IFD: {
                if (true == CheckReturnFlag()) {
                    mapped_life_cycle =
                        LifecycleState::RB_LIFECYCLE_STATE_RETURN;
                } else {
                    mapped_life_cycle =
                        LifecycleState::RB_LIFECYCLE_STATE_SERIES;
                }
                break;
            }
            case LIFECYCLE_ATE:
            case LIFECYCLE_HKP:
            case LIFECYCLE_RMA:
            case LIFECYCLE_RIP: {
                mapped_life_cycle = LifecycleState::RB_LIFECYCLE_STATE_INVALID;
                break;
            }
            default: {
                break;
            }
            }
        }
        SECM_LOG_I() << "Current lifecycle: ("
                     << static_cast<uint32_t>(mapped_life_cycle) << ")";
        return mapped_life_cycle;
    }
}

bool LifeCycleHandle::SetLifeCycle(std::vector<uint8_t> life_cycle_req) {
    if (life_cycle_req.size() !=
        LIFE_CYCLE_SIZE + NONCE_SIZE + IV_SIZE + GAMC_SIZE) {
        SECM_LOG_E() << "Life cycle request size:(" << life_cycle_req.size()
                     << ") should be:("
                     << LIFE_CYCLE_SIZE + NONCE_SIZE + IV_SIZE + GAMC_SIZE
                     << ")";
        return false;
    }
    SECM_LOG_I() << "Life cycle request size:" << life_cycle_req.size();

    const LifecycleState target_life_cycle = static_cast<LifecycleState>(
        life_cycle_req[0]);
#ifdef AUTH_FOR_IFD
    uint8_t *nouce = life_cycle_req.data() + LIFE_CYCLE_SIZE;
    uint8_t *iv = life_cycle_req.data() + LIFE_CYCLE_SIZE + NONCE_SIZE;
    uint8_t *gmac = life_cycle_req.data() + LIFE_CYCLE_SIZE + NONCE_SIZE +
                    IV_SIZE;
#endif
    uint32_t hb_res = 1;

    const LifecycleState current_life_cycle = GetLifeCycle();
    SECM_LOG_I() << "current lifecycle stats:"
                 << static_cast<uint32_t>(current_life_cycle);
    if (current_life_cycle == target_life_cycle) {
        SECM_LOG_I() << "Target Lifecycle And Current Lifecycle Are Same.";
        return true;
    }
    if (LifecycleState::RB_LIFECYCLE_STATE_CUSTOM == current_life_cycle &&
        LifecycleState::RB_LIFECYCLE_STATE_SERIES == target_life_cycle) {
        // set life cycle from mcu by EINC interface
        std::vector<uint8_t> resp_data;
        const std::vector<uint8_t> req_data{
            static_cast<uint8_t>(target_life_cycle)};
        hb_res = SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
            DESTINATION_TO_MASTERMCU,
            static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                     SECSERVICE_INC_LIFECYCLE_WRITE_REQUEST),
            req_data, resp_data);
        if (hb_res == 0 && resp_data.at(0) == 0) {
            SECM_LOG_I()
                << "Success to write lifecycle via MCU, current lifecycle:("
                << static_cast<uint32_t>(current_life_cycle)
                << ") target lifecycle:("
                << static_cast<uint32_t>(target_life_cycle) << ")";
            return true;
        }
        SECM_LOG_W() << "Set lifecycle failed from MCU";
#ifdef AUTH_FOR_IFD
        hb_res = hb_lifecycle_auth_write(LIFECYCLE_IFD, nouce, NONCE_SIZE, iv,
                                         IV_SIZE, gmac, GAMC_SIZE);
#else
        hb_res = hb_lifecycle_write(LIFECYCLE_IFD);
#endif
        if (hb_res != 0) {
            SECM_LOG_E() << "Failed to write lifecycle, current lifecycle:("
                         << static_cast<uint32_t>(current_life_cycle)
                         << ") target lifecycle:("
                         << static_cast<uint32_t>(target_life_cycle)
                         << ") res:(" << hb_res << ")";
            return false;
        } else {
            SECM_LOG_I() << "Success to write lifecycle, current lifecycle:("
                         << static_cast<uint32_t>(current_life_cycle)
                         << ") target lifecycle:("
                         << static_cast<uint32_t>(target_life_cycle) << ")";
            return true;
        }
    } else if (LifecycleState::RB_LIFECYCLE_STATE_SERIES ==
                   current_life_cycle &&
               LifecycleState::RB_LIFECYCLE_STATE_RETURN == target_life_cycle) {
        // set life cycle from mcu by EINC interface
        std::vector<uint8_t> resp_data;
        const std::vector<uint8_t> req_data{
            static_cast<uint8_t>(target_life_cycle)};
        hb_res = SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
            DESTINATION_TO_MASTERMCU,
            static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                     SECSERVICE_INC_LIFECYCLE_WRITE_REQUEST),
            req_data, resp_data);
        if (hb_res == 0 && resp_data.at(0) == 0) {
            SECM_LOG_I()
                << "Success to write lifecycle via MCU, current lifecycle:("
                << static_cast<uint32_t>(current_life_cycle)
                << ") target lifecycle:("
                << static_cast<uint32_t>(target_life_cycle) << ")";
            return true;
        }
        SECM_LOG_W() << "Set lifecycle failed from MCU";

        hb_res = hb_efuse_write(BANK_OF_RETURN_INDEX, MASK_OF_RETURN_BANK);
        if (hb_res != 0) {
            SECM_LOG_E() << "Failed to write lifecycle, current lifecycle:("
                         << static_cast<uint32_t>(current_life_cycle)
                         << ") target lifecycle:("
                         << static_cast<uint32_t>(target_life_cycle)
                         << ") res:(" << hb_res << ")";
            return false;
        } else {
            SECM_LOG_I() << "Success to write lifecycle, current lifecycle:("
                         << static_cast<uint32_t>(current_life_cycle)
                         << ") target lifecycle:("
                         << static_cast<uint32_t>(target_life_cycle) << ")";
            return true;
        }
    } else {
        SECM_LOG_E() << "Not supported lifecycle, current lifecycle:("
                     << static_cast<uint32_t>(current_life_cycle)
                     << ") target lifecycle:("
                     << static_cast<uint32_t>(target_life_cycle) << ")";
        return false;
    }
}

#ifdef SUPPORT_TC377
bool LifeCycleHandle::SetTC377LifeCycle(std::vector<uint8_t> life_cycle_req) {
    if (life_cycle_req.empty()) {
        SECM_LOG_E() << "Lifecycle Request Are Empty";
        return false;
    }
    LifecycleState target_life_cycle = static_cast<LifecycleState>(
        life_cycle_req[0]);

    uint32_t res = -1;
    std::vector<uint8_t> resp_data;
    std::vector<uint8_t> req_data{static_cast<uint8_t>(target_life_cycle)};
    res = SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
        DESTINATION_TO_TC377,
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_TC377_LIFECYCLE_WRITE_REQUEST),
        req_data, resp_data);
    if (res == 0 && resp_data.at(0) == 0) {
        SECM_LOG_I()
            << "Set Lifecycle of TC377 Successfully, Target Lifecycle:("
            << static_cast<uint32_t>(target_life_cycle) << ")";
        return true;
    }
    SECM_LOG_E() << "Failed to Set lifecycle of TC377";
    return false;
}

LifecycleState LifeCycleHandle::GetTC377LifeCycle() {
    uint32_t life_cycle = 0;
    LifecycleState mapped_life_cycle =
        LifecycleState::RB_LIFECYCLE_STATE_INVALID;
    uint32_t res = -1;

    // get life cycle from TC377 by EINC interface
    std::vector<uint8_t> resp_data;
    std::vector<uint8_t> req_data{
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_TC377_LIFECYCLE_READ_REQUEST)};
    res = SecEincClient::GetSecEincInstance().SendSyncReqToEinc(
        DESTINATION_TO_TC377,
        static_cast<uint8_t>(SecManager::SecServiceIncOperatorTypeId::
                                 SECSERVICE_INC_TC377_LIFECYCLE_READ_REQUEST),
        req_data, resp_data);

    if (res == 0 && resp_data.at(0) == 0) {
        SECM_LOG_I() << "Lifecycle from TC377: (" << resp_data.at(1) << ")";
        return static_cast<LifecycleState>(resp_data.at(1));
    }
    return LifecycleState::RB_LIFECYCLE_STATE_INVALID;
}

#endif
}  // namespace SecManager
