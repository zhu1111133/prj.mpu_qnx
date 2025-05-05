#ifndef DIAGSECURITYCLIENT_H_
#define DIAGSECURITYCLIENT_H_
#include "com/bosch/wave3/sec_manager/secmanagerinterface_proxy.h"
namespace diag {
namespace rbcommon {
namespace proxy {

class DiagSecurityClient
{
private:
    static std::unique_ptr<com::bosch::wave3::sec_manager::proxy::SecManagerInterfaceProxy> m_SecManagerInterface_Proxy;
    DiagSecurityClient();
    ~DiagSecurityClient();
    DiagSecurityClient(const DiagSecurityClient& copy) = delete;
    DiagSecurityClient& operator=(const DiagSecurityClient& assign) = delete;
    bool findAndSubscribeToSecManagerInterface();
public:    
    static DiagSecurityClient& getInstance()
    {
        static DiagSecurityClient instance;
        return instance;
    }
    //DID
    bool GetSignatureKeyType(SignatureKeyType& keyType);
    bool SetLifecycle(const std::vector<uint8_t>& lifecycle_req);
    bool GetLifecycle(uint8_t& lifecycleState);
    bool GetALLKeyInjectResult(const std::vector<uint8_t>& key_list, std::vector<uint8_t>& result);
    //RID
    void InjectKey(const uint8_t& key_id, const std::vector<uint8_t>& key_payload, std::vector<uint8_t>& result);
    void GetKeyInjectResult(const uint8_t& key_id, const uint8_t& storage_location, std::vector<uint8_t>& result);
    //Sec Function
    void GetSeed(const uint32_t seed_len, std::vector<uint8_t>& resp);
    void SecAccVerify(const std::vector<uint8_t>& verifyrequest, uint8_t& crypresult);
    void GetRBChallenge(std::vector<uint8_t>& rbSeed);
    void VerifyRBResponse(const std::vector<uint8_t>& rbKey, uint8_t& crypresult);
#if defined( __QNX__ )
    bool GetPublicKeyCheckSum(std::vector<uint8_t>& result);
    bool InjectOEMKey(const uint8_t key_id, const std::vector<uint8_t>& key_data);
    bool GetKeyStatus(const uint8_t key_id, uint8_t& keystatus);
    bool ResetRPAKey(const std::vector<uint8_t>& rpa_key);
    bool VerifyOEMResponse(const uint8_t key_id,const uint8_t sec_levl, const std::vector<uint8_t>& key_data);
#endif

};
}//proxy
}//rbcommon
}//diag

#endif
