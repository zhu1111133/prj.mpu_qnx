/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_ENGINE_DIA_SERVICE_ACCESS_INFO_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_SERVICE_ACCESS_INFO_H_INCLUDED

#include <dia_core.h>
#include <gmock/gmock.h>
#include <limits>
#include <list>
#include <map>
#include <vector>
namespace dia {

namespace security { class SecurityLevel; }

namespace engine {

constexpr uint8_t  DIA_ACCESS_CONTROL_UNKNOWN_LEVEL { 0xFFU };
constexpr uint8_t  DIA_ACCESS_CONTROL_UNKNOWN_SID { 0xFFU };
constexpr uint16_t DIA_ACCESS_CONTROL_UNKNOWN_DID { 0xFFFFU };

class ServiceAccessInfo
{
public:
   //! default constructor
   ServiceAccessInfo();

   ServiceAccessInfo( uint8_t const /*f_SID*/, uint8_t const /*f_DIDLen*/,
                      std::vector<uint8_t> const& /*f_Sessions*/, std::vector<UID> const& /*f_SecLevels*/,
                      uint32_t const /*f_MinBytes*/ = std::numeric_limits<uint32_t>::min(),
                      uint32_t const /*f_MaxBytes*/ = std::numeric_limits<uint32_t>::max()
                      )
   {
   }

   ServiceAccessInfo( uint8_t const /*f_SID*/, uint8_t const /*f_DIDLen*/,
                      std::vector<uint8_t> const& /*f_Sessions*/, std::vector<UID> const& /*f_SecLevels*/,
                      std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& /*f_BytesLengthMap*/
                      )
   {
   }

   ServiceAccessInfo( uint8_t const /*f_SID*/, uint8_t const /*f_DIDLen*/,
                      std::vector<uint8_t>&& /*f_Sessions*/, std::vector<UID>&& /*f_SecLevels*/,
                      uint32_t const /*f_MinBytes*/ = std::numeric_limits<uint32_t>::min(),
                      uint32_t const /*f_MaxBytes*/ = std::numeric_limits<uint32_t>::max()
                      )
   {
   }

   ServiceAccessInfo( uint8_t const /*f_SID*/, uint8_t const /*f_DIDLen*/,
                      std::vector<uint8_t>&& /*f_Sessions*/, std::vector<UID>&& /*f_SecLevels*/,
                      std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& /*f_BytesLengthMap*/
                      )
   {
   }

   ServiceAccessInfo( uint8_t const /*f_SID*/, uint16_t const /*f_DID*/, uint8_t const /*f_DIDLen*/,
                      uint8_t const /*f_RunLevel*/, std::vector<uint8_t> const& /*f_Sessions*/,
                      std::vector<UID> const& /*f_SecLevels*/,
                      uint32_t const /*f_MinBytes*/ = std::numeric_limits<uint32_t>::min(),
                      uint32_t const /*f_MaxBytes*/ = std::numeric_limits<uint32_t>::max()
                      )
   {
   }

   ServiceAccessInfo( uint8_t const /*f_SID*/, uint16_t const /*f_DID*/, uint8_t const /*f_DIDLen*/,
                      uint8_t const /*f_RunLevel*/, std::vector<uint8_t> const& /*f_Sessions*/,
                      std::vector<UID> const& /*f_SecLevels*/,
                      std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& /*f_BytesLengthMap*/
                      )
   {
   }

   ServiceAccessInfo( uint8_t const /*f_SID*/, uint16_t const /*f_DID*/, uint8_t const /*f_DIDLen*/,
                      uint8_t const /*f_RunLevel*/, std::vector<uint8_t>&& /*f_Sessions*/,
                      std::vector<UID>&& /*f_SecLevels*/,
                      uint32_t const /*f_MinBytes*/ = std::numeric_limits<uint32_t>::min(),
                      uint32_t const /*f_MaxBytes*/ = std::numeric_limits<uint32_t>::max()
                      )
   {
   }

   ServiceAccessInfo( uint8_t const /*f_SID*/, uint16_t const /*f_DID*/, uint8_t const /*f_DIDLen*/,
                      uint8_t const /*f_RunLevel*/, std::vector<uint8_t>&& /*f_Sessions*/,
                      std::vector<UID>&& /*f_SecLevels*/,
                      std::map<uint16_t, std::pair<uint32_t, uint32_t>> const& /*f_BytesLengthMap*/
                      )
   {
   }

   //! class destructor
   virtual ~ServiceAccessInfo()
   {
   }

   void setServiceID( uint8_t const /*f_SID*/ )
   {
   }

   MOCK_CONST_METHOD0( getServiceID, uint8_t() );

   void setSubFunctionID( uint16_t const /*f_DID*/ )
   {
   }

   MOCK_CONST_METHOD0( getSubFunctionID, uint16_t() );

   void setSubDIDSize( uint8_t const /*f_DIDLen*/ )
   {
   }

   MOCK_CONST_METHOD0( getSubDIDSize, uint8_t() );

   void setRunLevel( uint8_t const /*f_RunLevel*/ )
   {
   }

   MOCK_CONST_METHOD0( getRunLevel, uint8_t() );
   MOCK_CONST_METHOD1( checkRunLevel, bool (uint8_t const) );

   void setSupportMode( uint8_t const /*f_Mode*/ )
   {
   }

   MOCK_CONST_METHOD1( getMinBytes, uint32_t( uint16_t const ) );
   virtual uint32_t getMinBytes()
   {
      return getMinBytes( 0U );
   }

   MOCK_CONST_METHOD1( getMinRespBytes, uint32_t( uint16_t const ) );
   virtual uint32_t getMinRespBytes()
   {
      return getMinRespBytes( 0U );
   }

   void setMinBytes( uint32_t /*f_MinBytes*/, uint16_t const /*f_Idx*/ = 0U )
   {
   }

   MOCK_CONST_METHOD1( getMaxBytes, uint32_t( uint16_t const ) );
   virtual uint32_t getMaxBytes()
   {
      return getMaxBytes( 0U );
   }

   void setMaxBytes( uint32_t const /*f_MaxBytes*/, uint16_t const /*f_Idx*/ = 0U )
   {
   }
};

} // namespace engine

} // namespace dia

#endif // DIA_COREPLUGIN_ENGINE_DIA_SERVICE_ACCESS_INFO_H_INCLUDED
