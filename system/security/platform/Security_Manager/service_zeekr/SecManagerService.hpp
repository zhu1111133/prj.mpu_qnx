/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */
#ifndef ComSecManagerService_H_INCLUDED
#define ComSecManagerService_H_INCLUDED
#include <iostream>
#include <iomanip>
/* Include generated proxy-skeletons and impl_types*/
#include "com/bosch/wave3/sec_manager/secmanagerinterface_skeleton.h"

#include "ara/com/types.h"
#include "ara/per/key_value_storage.h"
#include "ara/core/string_view.h"
#include "IComponentSwc.hpp"

#include "life_cycle_handle.hpp"
#include "key_inject_handle.hpp"
#include "secure_access_handle.hpp"
#include "SecMLog.h"
#include "get_signature_key_type_handle.hpp"
#include "CalDgstClient.hpp"
#include "rsa_signature_verify_handle.hpp"
#include "persist_handle.hpp"

#include "gp_client/gp_client.hpp"
#include "key_provision.hpp"
#include "tc377_handle.hpp"

namespace rb {
namespace vrte {
// using namespace com::bosch::wave3::sec_manager;
class ComSecManagerService
    : public rb::pt::interfaces::IComponentSwc,
      public com::bosch::wave3::sec_manager::skeleton::
          SecManagerInterfaceSkeleton  // Skeleton should be interface name in
                                       // arxml file
{
 private:
    /* Fields */
    // ara::log::Logger &m_logger;

 public:
    explicit ComSecManagerService(
        const ara::com::InstanceIdentifier &f_instance);

    /* rule of big five */
    /// @brief Destructor
    ~ComSecManagerService() noexcept override = default;

    /// @brief Copy constructor
    ComSecManagerService(ComSecManagerService const &) = delete;

    /// @brief Copy Assignment operator
    ComSecManagerService &operator=(ComSecManagerService const &) & = delete;

    /// @brief  Move Constructor
    ComSecManagerService(ComSecManagerService &&) = delete;

    /// @brief Move Assignment Operator
    ComSecManagerService &operator=(ComSecManagerService &&) & = delete;

    // these three functions are required by inheritance of the virtual class
    // IComponentSwc
    int32_t Init() override;
    int32_t Run() override;
    int32_t Shutdown() override;

    /*methods*/
    ara::core::Future<com::bosch::wave3::sec_manager::OutputGetSeed> GetSeed(
        const uint32_t seed_len) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputSecAccVerify>
        SecAccVerify(const secaccverifyrequest sec_acc_req) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputGetHash> GetHash(
        const gethashrequest hash_req) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputRsaVerify>
        RsaVerify(const rsaverifyrequest rsa_ver_req) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputGetLifecycle>
        GetLifecycle(void) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputGetSignatureKeyType>
        GetSignatureKeyType(void) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputInjectKey>
        InjectKey(const uint8_t key_id,
                  const vector_uint8_t key_payload) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputGetKeyInjectResult>
        GetKeyInjectResult(const uint8_t key_id,
                           const uint8_t storage_location) override;
    ara::core::Future<
        com::bosch::wave3::sec_manager::OutputGetALLKeyInjectResult>
        GetALLKeyInjectResult(const vector_uint8_t keylist) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputSetLifecycle>
        SetLifecycle(const vector_uint8_t life_cycle_req) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputGetRBChallenge>
        GetRBChallenge() override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputVerifyRBResponse>
        VerifyRBResponse(const vector_uint8_t rb_response) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputSetSecureFlag>
        SetSecureFlag(const uint8_t flag) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputGetSecureFlag>
        GetSecureFlag(void) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputInjectOEMKey>
        InjectOEMKey(const KeyID key_id,
                     const vector_uint8_t key_data) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputInjectSWK1K2>
        InjectSWK1K2(const vector_uint8_t swk1,
                     const vector_uint8_t swk2) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputVerifyBFSignature>
        VerifyBFSignature(const vector_uint8_t signature,
                          const vector_uint8_t hash,
                          const rsaalrorithm algo) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputGenerateHash>
        GenerateHash(const vector_uint8_t data,
                     const hashalgorithm algo) override;
    ara::core::Future<
        com::bosch::wave3::sec_manager::OutputGetPublicKeyCheckSum>
        GetPublicKeyCheckSum() override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputGetKeyStatus>
        GetKeyStatus(const KeyID key_id) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputResetRPAKey>
        ResetRPAKey(const vector_uint8_t rpa_key) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputVerifyOEMResponse>
        VerifyOEMResponse(const OemSAResponse oem_response) override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputGetTC377Lifecycle>
        GetTC377Lifecycle() override;
    ara::core::Future<
        com::bosch::wave3::sec_manager::OutputSetJtagPflashPassword>
        SetJtagPflashPassword(const vector_uint8_t jtag_pwd,
                              const vector_uint8_t pflash_pwd,
                              const KeyOpCode op_code) override;
    ara::core::Future<
        com::bosch::wave3::sec_manager::OutputGetJtagPflashProtectionStatus>
        GetJtagPflashProtectionStatus() override;
    ara::core::Future<com::bosch::wave3::sec_manager::OutputGetHSMStatus>
        GetHSMStatus() override;
};

} /* namespace vrte */
} /* namespace rb */

#endif
