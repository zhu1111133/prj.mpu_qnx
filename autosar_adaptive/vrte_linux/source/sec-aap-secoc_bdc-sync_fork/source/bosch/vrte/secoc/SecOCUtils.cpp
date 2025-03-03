
#include "secoc/SecOCUtils.hpp"
#include "secoc/SecOCHelper.hpp"
#include <iostream>

#define SECOC_DEBUG

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{
SecOCUtils::SecOCUtils(): mLogger{logging::SecOCLogger::GetLogger()}
{
}

/* Return true when data ID is found within the initialized hashmap */
ara::com::secoc::VerificationStatusResult
SecOCUtils::SearchId(uint16_t dataID, std::unordered_map<uint16_t, SecOCAuthenticatorCfg>& hashmap)
{
    std::unordered_map<uint16_t, SecOCAuthenticatorCfg>::iterator it;
    it = hashmap.find(dataID);
    if (it != hashmap.end())
    {
        return ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;
    }
    else
    {
        return ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
    }
}
/* Checks whether the message data ID is valid and sets appropriate
 * ara::com::secoc::VerificationStatusResult */
ara::com::secoc::VerificationStatusResult
SecOCUtils::CheckMsgDataId(std::unordered_map<uint16_t, SecOCAuthenticatorCfg>& hashmap,
                           uint16_t dataID)
{
    // Check whether the received Data ID is part of the configuration
    ara::com::secoc::VerificationStatusResult errorCode = (SearchId(dataID, hashmap));
#ifdef SECOC_DEBUG
    if (errorCode != ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess)
    {
        mLogger.LogError() << "Data Id not found for message " << ara::log::HexFormat(dataID)
                          << " Check failed\n";
    }
    else
    {
        mLogger.LogDebug() << "Data ID Found for message= " << dataID << "\n";
        mLogger.LogDebug() << "Truncated Auth Length = " << hashmap[dataID].authInfoTxLength << "\n";
        mLogger.LogDebug() << "Freshness ID = " << hashmap[dataID].freshnessValID << "\n";
        mLogger.LogDebug() << "Total Freshness Length = " << hashmap[dataID].freshnessValueLength
                          << "\n";
        mLogger.LogDebug() << "Truncated Freshness Length = "
                          << hashmap[dataID].freshnessValueTxLength << "\n";
    }
#endif
    return errorCode;
}

/* Return effective freshness length that will be part of the message in Bit*/
uint16_t SecOCUtils::freshnessLengthInMsg(std::unordered_map<uint16_t, SecOCAuthenticatorCfg>& hashmap, uint16_t dataID)
{
    uint16_t freshnessLen = 0U;
    if (hashmap[dataID].freshnessValueLength > 0U)
    {
        /* If truncated, return truncated length else the entire freshness message */
        freshnessLen = (hashmap[dataID].freshnessValueTxLength > 0U) ?
                           hashmap[dataID].freshnessValueTxLength :
                           hashmap[dataID].freshnessValueLength;
    }
    return freshnessLen;
}

/* Returns the length of authenticator (freshness + mac value) which will be added by SecOC at the end of authentic
 * message in Byte*/
uint16_t SecOCUtils::authenticationLengthInMsg(std::unordered_map<uint16_t, SecOCAuthenticatorCfg>& hashmap,
                                               uint16_t                                             dataID)
{
    uint16_t authenticationLength = 0U; /* For incorrect dataID length returned will be 0 */

    /* Check whether the dataID is valid */
    auto retCode = CheckMsgDataId(hashmap, dataID);

  if (retCode == ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess)
  {
    // TODO: This logic needs to be revisited once trunacted FV and Auth support sizes which are non-multiples of 8 
    auto fvLengthBits = freshnessLengthInMsg(hashmap, dataID);
    auto fvLengthBytes = getMinBytesToStoreBits(fvLengthBits);
    
    auto authLengthBits = hashmap[dataID].authInfoTxLength;
    if( authLengthBits == 0U )
    {
      authLengthBits = k_macLength;
    }
    auto authLengthBytes = getMinBytesToStoreBits(authLengthBits);
    authenticationLength = static_cast<uint16_t>(authLengthBytes + fvLengthBytes);
  }
  return authenticationLength;
}

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch
