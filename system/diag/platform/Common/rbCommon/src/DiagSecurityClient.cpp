/* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
/* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287*/
/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678*/
#include "DiagSecurityClient.h"
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
#include "ara/core/future.h"
#include <cstdint>
namespace diag {
namespace rbcommon {
namespace proxy {


using com::bosch::wave3::sec_manager::OutputGetSignatureKeyType;
using com::bosch::wave3::sec_manager::OutputGetSeed;
using com::bosch::wave3::sec_manager::OutputSecAccVerify;
using com::bosch::wave3::sec_manager::OutputSetLifecycle;
using com::bosch::wave3::sec_manager::OutputGetLifecycle;
using com::bosch::wave3::sec_manager::OutputGetRBChallenge;
using com::bosch::wave3::sec_manager::OutputVerifyRBResponse;
using com::bosch::wave3::sec_manager::OutputInjectKey;
using com::bosch::wave3::sec_manager::OutputGetKeyInjectResult;
using com::bosch::wave3::sec_manager::OutputGetALLKeyInjectResult;
#if defined( __QNX__ )
using com::bosch::wave3::sec_manager::OutputGetPublicKeyCheckSum;
using com::bosch::wave3::sec_manager::OutputInjectOEMKey;
using com::bosch::wave3::sec_manager::OutputGetKeyStatus;
using com::bosch::wave3::sec_manager::OutputResetRPAKey;
using com::bosch::wave3::sec_manager::OutputVerifyOEMResponse;
#endif
std::unique_ptr<com::bosch::wave3::sec_manager::proxy::SecManagerInterfaceProxy> DiagSecurityClient::m_SecManagerInterface_Proxy = nullptr;

DiagSecurityClient::DiagSecurityClient() = default;

DiagSecurityClient::~DiagSecurityClient()
{
    if(m_SecManagerInterface_Proxy != nullptr)
    {
        m_SecManagerInterface_Proxy = nullptr;
    }
}

bool DiagSecurityClient::findAndSubscribeToSecManagerInterface() //PRQA S 4212 #RB_DEVIATION_PJ-W3_qacpp_4212
{
    bool ret{false};

    if (m_SecManagerInterface_Proxy == nullptr)
    {
        const ara::com::InstanceIdentifier insIden("1");
        const auto serviceHandlesResult =
            com::bosch::wave3::sec_manager::proxy::SecManagerInterfaceProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                DIAG_LOG_I << "findAndSubscribeToSecManagerInterface(): Get proxy";
                m_SecManagerInterface_Proxy = std::make_unique<com::bosch::wave3::sec_manager::proxy::SecManagerInterfaceProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "findAndSubscribeToSecManagerInterface(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "findAndSubscribeToSecManagerInterface(): server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "findAndSubscribeToSecManagerInterface(): server has found, not need to find";
    }

    return ret;
}

bool DiagSecurityClient::GetSignatureKeyType(SignatureKeyType& keyType)
{
    bool ret = false;
    if (!findAndSubscribeToSecManagerInterface())
    {
        DIAG_LOG_E << "[DiagSecurityClient] read() can not find service : SecInterface ";
    }
    else
    {
        auto getResFuture = m_SecManagerInterface_Proxy->GetSignatureKeyType();
        OutputGetSignatureKeyType output{};
        if(getFutureResult(output, std::move(getResFuture), 20000))
        {
            keyType = output.current_signature_key_type;
            DIAG_LOG_D << "GetSignatureKeyType() get signature public key status is " << static_cast<uint8_t>(keyType);
            ret = true;
        }
        else
        {
            DIAG_LOG_E << "GetSignatureKeyType timeout";
        }
    }
    return ret;
}

void DiagSecurityClient::GetSeed(const uint32_t seed_len, std::vector<uint8_t>& resp)
{
    if (!findAndSubscribeToSecManagerInterface())
    {
        DIAG_LOG_E << "[DiagSecurityClient] read() can not find service : SecInterface ";
        return;
    }

    auto getSeedFuture = m_SecManagerInterface_Proxy->GetSeed(seed_len);
    OutputGetSeed output{};

    if(getFutureResult(output, std::move(getSeedFuture), 20000)) /*PRQA S 3228 ++*/
    {
        auto ret_value = output.seed_result;
        DIAG_LOG_D << "GetSeed() seed is: " << Diag::bin2hexstr(ret_value.seed_str, true) << " result is: " << static_cast<uint8_t>(ret_value.result);
        if (crypresult::SUCCESS == ret_value.result)
        {
            DIAG_LOG_I << "GetSeed(): Seed get success";
            resp.assign(ret_value.seed_str.begin(),ret_value.seed_str.end());
        }
        else
        {
            DIAG_LOG_E << "GetSeed(): Seed get failed";
        }
    }
    else
    {
        DIAG_LOG_E << "GetSeed(): get seed timeout";
    }
}

void DiagSecurityClient::SecAccVerify(const std::vector<uint8_t>& verifyrequest, uint8_t& crypresult)
{
    if (!findAndSubscribeToSecManagerInterface())
    {
        DIAG_LOG_E << "[DiagSecurityClient] read() can not find service : SecInterface ";
        return;
    }

    DIAG_LOG_I << "CompareKey(): Call SecAccVerify";
    secaccverifyrequest verify_key{};
    verify_key.sec_level = verifyrequest[0];
    verify_key.cmac_str.assign(verifyrequest.begin()+1, verifyrequest.end());
    DIAG_LOG_D << "CompareKey(): key length: "  << verify_key.cmac_str.size() << " content: " << Diag::bin2hexstr(verify_key.cmac_str, true);
    auto compareFuture = m_SecManagerInterface_Proxy->SecAccVerify(std::move(verify_key));
    OutputSecAccVerify output{};

    if(getFutureResult(output, std::move(compareFuture), 20000)) /*PRQA S 3228 ++*/
    {
        const auto ret_value = output.sec_acc_ver_result;
        DIAG_LOG_D << "CompareKey() verify result is: " << static_cast<uint8_t>(ret_value);
        if (crypresult::SUCCESS == ret_value)
        {
            DIAG_LOG_I << "CompareKey(): Verified success";
            crypresult = static_cast<uint8_t>(ret_value);
        }
        else
        {
            DIAG_LOG_I << "CompareKey(): Verified failed invalid key";
            crypresult = static_cast<uint8_t>(ret_value);
        }
    }
    else
    {
        DIAG_LOG_E << "SecAccVerify timeout";
        crypresult = 0xffu;
    }
}

void DiagSecurityClient::GetRBChallenge(std::vector<uint8_t>& rbSeed)
{
    if (!findAndSubscribeToSecManagerInterface())
    {
        DIAG_LOG_E << "[DiagSecurityClient] read() can not find service : SecInterface ";
        return;
    }

    auto getSeedFuture = m_SecManagerInterface_Proxy->GetRBChallenge();
    OutputGetRBChallenge output{};

    if(getFutureResult(output, std::move(getSeedFuture), 20000)) /*PRQA S 3228 ++*/
    {
        auto ret_value = output.challenge_result;
        DIAG_LOG_D << "GetRBChallenge() result is: " << static_cast<uint8_t>(ret_value.result) << " seed is: " << Diag::bin2hexstr(ret_value.seed_str, true);
        if (crypresult::SUCCESS == ret_value.result)
        {
            DIAG_LOG_I << "GetRBChallenge(): Seed get success";
            rbSeed.assign(ret_value.seed_str.begin(),ret_value.seed_str.end());
        }
        else
        {
            DIAG_LOG_E << "GetRBChallenge(): Seed get failed";
        }
    }
    else
    {
        DIAG_LOG_E << "GetRBChallenge(): get seed timeout";
    }
}

void DiagSecurityClient::VerifyRBResponse(const std::vector<uint8_t>& rbKey, uint8_t& crypresult)
{
    if (!findAndSubscribeToSecManagerInterface())
    {
        DIAG_LOG_E << "[DiagSecurityClient] read() can not find service : SecInterface ";
        return;
    }

    DIAG_LOG_D << "VerifyRBResponse(): key length: "  << rbKey.size() << " content: " << Diag::bin2hexstr(rbKey, true);
    auto compareFuture = m_SecManagerInterface_Proxy->VerifyRBResponse(rbKey);
    OutputVerifyRBResponse output{};

    if(getFutureResult(output, std::move(compareFuture), 20000)) /*PRQA S 3228 ++*/
    {
        const auto ret_value = output.result;
        DIAG_LOG_D << "VerifyRBResponse() verify result is: " << static_cast<uint8_t>(ret_value);
        if (crypresult::SUCCESS == ret_value)
        {
            DIAG_LOG_I << "VerifyRBResponse(): Verified success";
            crypresult = static_cast<uint8_t>(ret_value);
        }
        else
        {
            DIAG_LOG_I << "VerifyRBResponse(): Verified failed invalid key";
            crypresult = static_cast<uint8_t>(ret_value);
        }
    }
    else
    {
        DIAG_LOG_E << "VerifyRBResponse(): timeout";
        crypresult = 0xffu;
    }
}

bool DiagSecurityClient::SetLifecycle(const std::vector<uint8_t>& lifecycle_req)
{
    bool ret = false;
    if (!findAndSubscribeToSecManagerInterface())
    {
        DIAG_LOG_E << "[DiagSecurityClient] read() can not find service : SecInterface ";
    }
    else
    {
        vector_uint8_t setlifecyclereq;
        setlifecyclereq.assign(lifecycle_req.begin(), lifecycle_req.end());

        auto compareFuture = m_SecManagerInterface_Proxy->SetLifecycle(std::move(setlifecyclereq));

        OutputSetLifecycle output{};

        if(getFutureResult(output, std::move(compareFuture), 20000)) /*PRQA S 3228 ++*/
        {
            const auto ret_value = output.set_lifecycle_result;
            DIAG_LOG_D << "SetLifecycle result is: " << static_cast<uint8_t>(ret_value);
            if (crypresult::SUCCESS == ret_value)
            {
                DIAG_LOG_I << "SetLifecycle success";
                ret = true;
            }
            else
            {
                DIAG_LOG_I << "SetLifecycle failed";
            }
        }
        else
        {
            DIAG_LOG_E << "SetLifecycle timeout";

        }
    }
    return ret;
}

bool DiagSecurityClient::GetLifecycle(uint8_t& lifecycleState)
{
    bool ret = false;

    if (!findAndSubscribeToSecManagerInterface())
    {
        DIAG_LOG_E << "[DiagSecurityClient] read() can not find service : SecInterface ";
    }
    else
    {
        auto getlifecycleFuture = m_SecManagerInterface_Proxy->GetLifecycle();
        OutputGetLifecycle output{};

        if(getFutureResult(output, std::move(getlifecycleFuture), 20000)) /*PRQA S 3228 ++*/
        {
            lifecycleState = static_cast<uint8_t>(output.current_lifecycle_state);
            ret = true;
            DIAG_LOG_D << "GetLifecycle() result is: " << lifecycleState;
        }
        else
        {
            DIAG_LOG_E << "GetLifecycle timeout";
        }
    }
    return ret;
}

void DiagSecurityClient::InjectKey(const uint8_t& key_id, const std::vector<uint8_t>& key_payload, std::vector<uint8_t>& result)
{
    if (!findAndSubscribeToSecManagerInterface())
    {
        DIAG_LOG_E << "[DiagSecurityClient] read() can not find service : SecInterface ";
        return;
    }

    vector_uint8_t keydata;

    keydata.assign(key_payload.begin(),key_payload.end());

    auto injectkeyFuture = m_SecManagerInterface_Proxy->InjectKey(key_id, std::move(keydata));
    OutputInjectKey output{};

    if(getFutureResult(output, std::move(injectkeyFuture), 20000)) /*PRQA S 3228 ++*/
    {
        DIAG_LOG_D << "InjectKey() result is key id: " << output.inject_result.key_id
                   << "result staus" << static_cast<uint8_t> (output.inject_result.inject_status);
        result.push_back(output.inject_result.key_id);
        result.push_back(static_cast<uint8_t> (output.inject_result.inject_status));
    }
    else
    {
        DIAG_LOG_E << "InjectKey timeout";
    }
}

void DiagSecurityClient::GetKeyInjectResult(const uint8_t& key_id, const uint8_t& storage_location, std::vector<uint8_t>& result)
{
    if (!findAndSubscribeToSecManagerInterface())
    {
        DIAG_LOG_E << "GetKeyInjectResult can not find service : SecInterface ";
        return;
    }

    auto GetKeyInjectResultFuture = m_SecManagerInterface_Proxy->GetKeyInjectResult(key_id, storage_location);
    OutputGetKeyInjectResult output{};

    if(getFutureResult(output, std::move(GetKeyInjectResultFuture), 20000)) /*PRQA S 3228 ++*/
    {
        DIAG_LOG_D << "GetKeyInjectResult() result is key id: " << output.inject_result.key_id
                   << "result staus" << static_cast<uint8_t> (output.inject_result.inject_status);
        result.push_back(output.inject_result.key_id);
        result.push_back(static_cast<uint8_t> (output.inject_result.inject_status));
    }
    else
    {
        DIAG_LOG_E << "GetKeyInjectResult timeout";
    }
}

bool DiagSecurityClient::GetALLKeyInjectResult(const std::vector<uint8_t>& key_list, std::vector<uint8_t>& result)
{
    bool ret = false;

    if (!findAndSubscribeToSecManagerInterface())
    {
        DIAG_LOG_E << "GetALLKeyInjectResult can not find service : SecInterface ";
    }
    else
    {
        vector_uint8_t keydata;
        keydata.assign(key_list.begin(),key_list.end());
        auto GetALLKeyInjectResultFuture = m_SecManagerInterface_Proxy->GetALLKeyInjectResult(std::move(keydata));
        OutputGetALLKeyInjectResult output{};

        if(getFutureResult(output, std::move(GetALLKeyInjectResultFuture), 20000)) /*PRQA S 3228 ++*/
        {
            if(output.keystatus.size() != 0)
            {
                for(uint8_t i = 0; i < output.keystatus.size(); i++) //PRQA S 4687 #RB_DEVIATION_PJ-W3_qacpp_4687
                {
                    result.push_back(static_cast<uint8_t>(output.keystatus[i]));
                }

                DIAG_LOG_D << "GetALLKeyInjectResult() result is ok"<< Diag::bin2hexstr(result,true);
                ret = true;
            }
            else
            {
                DIAG_LOG_E << "GetALLKeyInjectResult key size is null";
            }
        }
        else
        {
            DIAG_LOG_E << "GetALLKeyInjectResult timeout";
        }
    }
    return ret;
}
#if defined( __QNX__ )
bool DiagSecurityClient::GetPublicKeyCheckSum(std::vector<uint8_t>& result)
{
    bool ret = false;

    if (!findAndSubscribeToSecManagerInterface())
    {
        DIAG_LOG_E << "GetPublicKeyCheckSum can not find service : SecInterface ";
        return ret;
    }

    auto GetPublicKeyCheckSumFuture = m_SecManagerInterface_Proxy->GetPublicKeyCheckSum();
    OutputGetPublicKeyCheckSum output{};

    if(getFutureResult(output, std::move(GetPublicKeyCheckSumFuture), 20000)) /*PRQA S 3228 ++*/
    {
        if(output.result.result == op_status::SUCCESS)
        {
            result.assign(output.result.pubkey_sum.begin(), output.result.pubkey_sum.end());
            ret = true;
        }
        else 
        {
            DIAG_LOG_E << "GetPublicKeyCheckSum result failed : SecInterface " << static_cast<uint8_t>(output.result.result);
        }  
    }
    else
    {
        DIAG_LOG_E << "GetPublicKeyCheckSum timeout";
    }

    return ret;
}

bool DiagSecurityClient::InjectOEMKey(const uint8_t key_id, const std::vector<uint8_t>& key_data)
{
    bool ret = false;

    if (!findAndSubscribeToSecManagerInterface())
    {
        DIAG_LOG_E << "InjectOEMKey can not find service : SecInterface ";
        return ret;
    }
    vector_uint8_t key;

    key.assign(key_data.begin(),key_data.end());

    auto InjectOEMKeyFuture = m_SecManagerInterface_Proxy->InjectOEMKey(static_cast<KeyID>(key_id), key);
    OutputInjectOEMKey output{};

    if(getFutureResult(output, std::move(InjectOEMKeyFuture), 20000)) /*PRQA S 3228 ++*/
    {
        if(output.result == op_status::SUCCESS)
        {
            ret = true;
        }
        else 
        {
            DIAG_LOG_E << "InjectOEMKey result failed : SecInterface " << static_cast<uint8_t>(output.result);
        } 
    }
    else
    {
        DIAG_LOG_E << "InjectOEMKey timeout";
    }

    return ret;
}

bool DiagSecurityClient::GetKeyStatus(const uint8_t key_id, uint8_t& keystatus)
{
    bool ret = false;
    if (!findAndSubscribeToSecManagerInterface())
    {
        DIAG_LOG_E << "GetKeyStatus can not find service : SecInterface ";
        return ret;
    }

    auto GetKeyStatusFuture = m_SecManagerInterface_Proxy->GetKeyStatus(static_cast<KeyID>(key_id));
    OutputGetKeyStatus output{};

    if(getFutureResult(output, std::move(GetKeyStatusFuture), 20000)) /*PRQA S 3228 ++*/
    {
        if(output.result.result == op_status::SUCCESS)
        {
            keystatus = static_cast<uint8_t>(output.result.status);
            ret =true;
            DIAG_LOG_I << "GetKeyStatus : " << static_cast<uint8_t>(output.result.status);
        }
        else 
        {
            DIAG_LOG_E << "GetKeyStatus result failed : SecInterface " << static_cast<uint8_t>(output.result.result);
        }
    }
    else
    {
        DIAG_LOG_E << "GetKeyStatus timeout";
    }
    return ret;
}

bool DiagSecurityClient::ResetRPAKey(const std::vector<uint8_t>& rpa_key)
{
    bool ret = false;
    if (!findAndSubscribeToSecManagerInterface())
    {
        DIAG_LOG_E << "ResetRPAKey can not find service : SecInterface ";
        return ret;
    }

    vector_uint8_t key;

    key.assign(rpa_key.begin(),rpa_key.end());

    auto ResetRPAKeyFuture = m_SecManagerInterface_Proxy->ResetRPAKey(key);
    OutputResetRPAKey output{};

    if(getFutureResult(output, std::move(ResetRPAKeyFuture), 20000)) /*PRQA S 3228 ++*/
    {
       if(output.result == op_status::SUCCESS)
        {
            ret =true;
        }
        else 
        {
            DIAG_LOG_E << "GetKeyStatus result failed : SecInterface " << static_cast<uint8_t>(output.result);
        }
    }
    else
    {
        DIAG_LOG_E << "GetKeyStatus timeout";
    }
    return ret;
}

bool DiagSecurityClient::VerifyOEMResponse(const uint8_t key_id, const uint8_t sec_levl,const std::vector<uint8_t>& key_data)
{
    bool ret = false;
    if (!findAndSubscribeToSecManagerInterface())
    {
        DIAG_LOG_E << "VerifyOEMResponse can not find service : SecInterface ";
        return ret;
    }
 
    OemSAResponse response;
    response.oem_id = static_cast<OemID>(key_id);
    response.sec_level = static_cast<SecurityLevel>(sec_levl);
    response.response_data.assign(key_data.cbegin(),key_data.cend());
    
    auto VerifyOEMResponseFuture = m_SecManagerInterface_Proxy->VerifyOEMResponse(response);

    OutputVerifyOEMResponse output{};

    if(getFutureResult(output, std::move(VerifyOEMResponseFuture), 20000)) /*PRQA S 3228 ++*/
    {
       if(output.result == op_status::SUCCESS)
        {
            ret =true;
        }
        else 
        {
            DIAG_LOG_E << "VerifyOEMResponse result failed : SecInterface " << static_cast<uint8_t>(output.result);
        }
    }
    else
    {
        DIAG_LOG_E << "VerifyOEMResponse timeout";
    }
    return ret;
}
#endif
} // namespace proxy
} // namespace rbcommon
} // namespace diag
